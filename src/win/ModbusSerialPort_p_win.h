#ifndef MODBUSSERIALPORT_P_WIN_H
#define MODBUSSERIALPORT_P_WIN_H

#include <Windows.h>

#include "../ModbusSerialPort_p.h"

BYTE winParity(Parity v)
{
    switch (v)
    {
    case NoParity   : return NOPARITY   ;
    case EvenParity : return EVENPARITY ;
    case OddParity  : return ODDPARITY  ;
    case SpaceParity: return SPACEPARITY;
    case MarkParity : return MARKPARITY ;
    default         : return NOPARITY   ;
    }
}

BYTE winStopBits(StopBits v)
{
    switch (v)
    {
    case OneStop       : return ONESTOPBIT  ;
    case OneAndHalfStop: return ONE5STOPBITS;
    case TwoStop       : return TWOSTOPBITS ;
    default            : return ONESTOPBIT  ;
    }
}

void winFillDCBFlowControl(DCB *dcb, FlowControl v)
{
    dcb->fInX = FALSE;
    dcb->fOutX = FALSE;
    dcb->fOutxCtsFlow = FALSE;
    if (dcb->fRtsControl == RTS_CONTROL_HANDSHAKE)
        dcb->fRtsControl = RTS_CONTROL_DISABLE;
    switch (v)
    {
    case NoFlowControl:
        break;
    case SoftwareControl:
        dcb->fInX = TRUE;
        dcb->fOutX = TRUE;
        break;
    case HardwareControl:
        dcb->fOutxCtsFlow = TRUE;
        dcb->fRtsControl = RTS_CONTROL_HANDSHAKE;
        break;
    default:
        break;
    }
}

class ModbusSerialPortPrivateWin : public ModbusSerialPortPrivate
{
public:
    ModbusSerialPortPrivateWin(ModbusFramePrivate *f, bool blocking) :
        ModbusSerialPortPrivate(f, blocking)
    {
        this->serialPort = INVALID_HANDLE_VALUE;
        this->timestamp = 0;
        if (blocking)
        {
            writeMethod = &ModbusSerialPortPrivateWin::blockingWrite;
            readMethod  = &ModbusSerialPortPrivateWin::blockingRead ;
        }
        else
        {
            writeMethod = &ModbusSerialPortPrivateWin::nonBlockingWrite;
            readMethod  = &ModbusSerialPortPrivateWin::nonBlockingRead ;
        }
        oWrite.hEvent = NULL;
        oRead.hEvent = NULL;
    }

    ~ModbusSerialPortPrivateWin()
    {
        if (serialPort != INVALID_HANDLE_VALUE)
            CloseHandle(serialPort);
        if (oWrite.hEvent != NULL)
            CloseHandle(oWrite.hEvent);
        if (oRead.hEvent != NULL)
            CloseHandle(oRead.hEvent);
    }

public:
    inline bool serialPortIsInvalid() const { return serialPort == INVALID_HANDLE_VALUE; }
    inline bool serialPortIsValid() const { return serialPort != INVALID_HANDLE_VALUE; }
    inline bool serialPortIsOpen() const { return serialPortIsValid(); }
    inline void serialPortClose() { CloseHandle(serialPort); serialPort = INVALID_HANDLE_VALUE; }
    inline void timestampRefresh() { timestamp = GetTickCount(); }

public:
    StatusCode blockingWrite();
    StatusCode blockingRead();
    StatusCode nonBlockingWrite();
    StatusCode nonBlockingRead();

public:
    inline void zeroOverlapped(OVERLAPPED &o)
    {
        if (o.hEvent != NULL)
            CloseHandle(o.hEvent);
        ::ZeroMemory(&o, sizeof(OVERLAPPED));
    }

    inline void closeEventHandle(OVERLAPPED &o)
    {
        CloseHandle(o.hEvent);
        o.hEvent = NULL;
    }

public:
    HANDLE serialPort;
    DWORD timestamp;
    OVERLAPPED oWrite;
    OVERLAPPED oRead;

    typedef StatusCode (ModbusSerialPortPrivateWin::*RWMethodPtr_t)();
    RWMethodPtr_t writeMethod;
    RWMethodPtr_t readMethod ;
};

StatusCode ModbusSerialPortPrivateWin::blockingWrite()
{
    BOOL r;
    this->state = STATE_OPENED;
    PurgeComm(this->serialPort, PURGE_TXCLEAR|PURGE_RXCLEAR);
    r =  WriteFile(this->serialPort, this->buff(), this->buffSize(), NULL, NULL);
    if (!r)
    {
        DWORD err = GetLastError();
        return this->setError(Status_BadSerialWrite, StringLiteral("Error while writing '") + this->portName() +
                                                     StringLiteral("' serial port. Error code: ") + toModbusString(err) +
                                                     StringLiteral(". ") + getLastErrorText());
    }
    return Status_Good;
}

StatusCode ModbusSerialPortPrivateWin::blockingRead()
{
    BOOL r;
    DWORD c;
    this->state = STATE_OPENED;
    r = ReadFile(this->serialPort, this->buff(), this->buffMaxSize(), &c, NULL);
    if (!r)
    {
        DWORD err = GetLastError();
        return this->setError(Status_BadSerialRead, StringLiteral("Error while reading '") + this->portName() +
                                                    StringLiteral("' serial port. Error code: ") + toModbusString(err) +
                                                    StringLiteral(". ") + getLastErrorText());
    }
    this->setBuffSize(static_cast<uint16_t>(c));
    return Status_Good;
}

StatusCode ModbusSerialPortPrivateWin::nonBlockingWrite()
{
    BOOL r;
    bool fRepeatAgain;
    do
    {
        fRepeatAgain = false;
        switch (this->state)
        {
        case STATE_OPENED:
        case STATE_PREPARE_TO_WRITE:
            // Note: clean read buffer from garbage before write
            PurgeComm(this->serialPort, PURGE_TXCLEAR|PURGE_RXCLEAR);
            zeroOverlapped(this->oWrite);
            this->oWrite.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
            if (this->oWrite.hEvent == NULL)
            {
                this->state = STATE_OPENED;
                DWORD err = GetLastError();
                return this->setError(Status_BadSerialWrite, StringLiteral("Error while writing '") + this->portName() +
                                                             StringLiteral("' serial port (CreateEvent). Error code: ") + toModbusString(err) +
                                                             StringLiteral(". ") + getLastErrorText());
            }
            this->timestampRefresh();
            this->state = STATE_WAIT_FOR_WRITE;
            MB_FALLTHROUGH
        case STATE_WAIT_FOR_WRITE:
        case STATE_WAIT_FOR_WRITE_ALL:
            r =  WriteFile(this->serialPort, this->buff(), this->buffSize(), NULL, &this->oWrite);
            if (!r)
            {
                DWORD err = GetLastError();
                if (err != ERROR_IO_PENDING)
                {
                    this->state = STATE_OPENED;
                    closeEventHandle(this->oWrite);
                    return this->setError(Status_BadSerialWrite, StringLiteral("Error while writing '") + this->portName() +
                                                                 StringLiteral("' serial port (WriteFile). Error code: ") + toModbusString(err) +
                                                                 StringLiteral(". ") + getLastErrorText());
                }
            }
            this->state = STATE_OPENED;
            closeEventHandle(this->oWrite);
            return Status_Good;
        default:
            if (this->serialPortIsOpen())
            {
                this->state = STATE_OPENED;
                fRepeatAgain = true;
            }
            else
                return this->setError(Status_BadSerialWrite, StringLiteral("Internal error"));
            break;
        }
    }
    while (fRepeatAgain);
    return Status_Processing;
}

StatusCode ModbusSerialPortPrivateWin::nonBlockingRead()
{
    DWORD c;
    BOOL r;
    bool fRepeatAgain;
    do
    {
        fRepeatAgain = false;
        switch(this->state)
        {
        case STATE_OPENED:
        case STATE_PREPARE_TO_READ:
            zeroOverlapped(this->oRead);
            this->oRead.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
            if (this->oRead.hEvent == NULL)
            {
                this->state = STATE_OPENED;
                DWORD err = GetLastError();
                return this->setError(Status_BadSerialWrite, StringLiteral("Error while reading '") + this->portName() +
                                                             StringLiteral("' serial port (CreateEvent). Error code: ") + toModbusString(err) +
                                                             StringLiteral(". ") + getLastErrorText());
            }
            this->setBuffSize(0);
            this->timestampRefresh();
            this->state = STATE_WAIT_FOR_READ;
            MB_FALLTHROUGH
        case STATE_WAIT_FOR_READ:
            // read first bytes
            r = ReadFile(this->serialPort, this->buff(), this->buffMaxSize(), &c, &this->oRead);
            if (!r)
            {
                DWORD err = GetLastError();
                if (err != ERROR_IO_PENDING)
                {
                    this->state = STATE_OPENED;
                    closeEventHandle(this->oRead);
                    return this->setError(Status_BadSerialRead, StringLiteral("Error while reading '") + this->portName() +
                                                                StringLiteral("' serial port (ReadFile). Error code: ") + toModbusString(err) +
                                                                StringLiteral(". ") + getLastErrorText());
                }
            }
            if (c > 0)
            {
                this->addBuffSize(static_cast<uint16_t>(c));
                if ((this->timeoutInterByte() == 0) || // timeoutInterByte = 0 means no need to wait next bytes
                    (this->buffSize() == this->buffMaxSize()))    // input buffer is full. Try to handle it
                {
                    this->state = STATE_OPENED;
                    return Status_Good;
                }
                if (this->buffSize() > this->buffMaxSize())
                {
                    this->state = STATE_OPENED;
                    closeEventHandle(this->oRead);
                    return this->setError(Status_BadReadBufferOverflow, StringLiteral("Error while reading '") + this->portName() +
                                                                        StringLiteral("' serial port. Read buffer overflow"));
                }
            }
            else if (GetTickCount() - this->timestamp >= this->timeoutFirstByte()) // waiting timeout read first byte elapsed
            {
                this->state = STATE_OPENED;
                closeEventHandle(this->oRead);
                return this->setError(Status_BadSerialReadTimeout, StringLiteral("Error while reading '") + this->portName() +
                                                                   StringLiteral("' serial port. Timeout"));
            }
            else
            {
                break;
            }
            this->timestampRefresh();
            this->state = STATE_WAIT_FOR_READ_ALL;
            MB_FALLTHROUGH
        case STATE_WAIT_FOR_READ_ALL:
            // read next bytes
            r = ReadFile(this->serialPort, this->buffNext(), this->buffFreeSize(), &c, &this->oRead);
            if (!r)
            {
                DWORD err = GetLastError();
                if (err != ERROR_IO_PENDING)
                {
                    this->state = STATE_OPENED;
                    closeEventHandle(this->oRead);
                    return this->setError(Status_BadSerialRead, StringLiteral("Error while reading '") + this->portName() +
                                                                StringLiteral("' serial port. Error code: ") + toModbusString(err) +
                                                                StringLiteral(". ") + getLastErrorText());
                }
            }
            if (c > 0)
            {
                this->addBuffSize(static_cast<uint16_t>(c));
                if (this->buffSize() == this->buffMaxSize()) // input buffer is full. Try to handle it
                {
                    this->state = STATE_OPENED;
                    return Status_Good;
                }
                if (this->buffSize() > this->buffMaxSize())
                {
                    closeEventHandle(this->oRead);
                    return this->setError(Status_BadReadBufferOverflow, StringLiteral("Error while reading '") + this->portName() +
                                                                        StringLiteral("' serial port. Read buffer overflow"));
                }
                this->timestampRefresh();
            }
            else if (GetTickCount() - this->timestamp >= this->timeoutInterByte()) // waiting timeout read next byte elapsed
            {
                this->state = STATE_OPENED;
                closeEventHandle(this->oRead);
                return Status_Good;
            }
            return Status_Processing;
        default:
            if (this->serialPortIsOpen())
            {
                this->state = STATE_OPENED;
                fRepeatAgain = true;
            }
            else
                return this->setError(Status_BadSerialRead, StringLiteral("Internal error"));
            break;
        }
    }
    while (fRepeatAgain);
    return Status_Processing;
}

static inline ModbusSerialPortPrivateWin *d_win(ModbusPortPrivate *d_ptr) { return static_cast<ModbusSerialPortPrivateWin*>(d_ptr); }

#endif // MODBUSSERIALPORT_P_WIN_H
