/*!
 * \file   Modbus.h
 * \brief  Contains general definitions of the Modbus protocol.
 *
 * \author serhmarch
 * \date   May 2024
 */
#ifndef MODBUS_H
#define MODBUS_H

#include <string>
#include <list>

#include "ModbusGlobal.h"

class ModbusPort;
class ModbusClientPort;
class ModbusServerPort;

// --------------------------------------------------------------------------------------------------------
// ------------------------------------------- Modbus interface -------------------------------------------
// --------------------------------------------------------------------------------------------------------

/*! \brief Main interface of Modbus communication protocol.

    \details `ModbusInterface` constains list of functions that ModbusLib is supported.
    There are such functions as:
    * 1  (0x01) - `READ_COILS`
    * 2  (0x02) - `READ_DISCRETE_INPUTS`
    * 3  (0x03) - `READ_HOLDING_REGISTERS`
    * 4  (0x04) - `READ_INPUT_REGISTERS`
    * 5  (0x05) - `WRITE_SINGLE_COIL`
    * 6  (0x06) - `WRITE_SINGLE_REGISTER`
    * 7  (0x07) - `READ_EXCEPTION_STATUS`
    * 8  (0x08) - `DIAGNOSTICS`
    * 11 (0x0B) - `GET_COMM_EVENT_COUNTER`
    * 12 (0x0C) - `GET_COMM_EVENT_LOG`
    * 15 (0x0F) - `WRITE_MULTIPLE_COILS`
    * 16 (0x10) - `WRITE_MULTIPLE_REGISTERS`
    * 17 (0x11) - `REPORT_SERVER_ID`
    * 20 (0x14) - `READ_FILE_RECORD`
    * 21 (0x15) - `WRITE_FILE_RECORD`
    * 22 (0x16) - `MASK_WRITE_REGISTER`
    * 23 (0x17) - `READ_WRITE_MULTIPLE_REGISTERS`
    * 24 (0x18) - `READ_FIFO_QUEUE`
    * 43 (0x2B) - `ENCAPSULATED_INTERFACE_TRANSPORT` (Read Device Identification, MEI type 0x0E)

    Default implementation of every Modbus function returns `Modbus::Status_BadIllegalFunction`.
 */
class MODBUS_EXPORT ModbusInterface
{
public:

#ifndef MBF_READ_COILS_DISABLE
    /// \details Function for read discrete outputs (coils, 0x bits).
    /// \param[in]  unit    Address of the remote Modbus device.
    /// \param[in]  offset  Starting offset (0-based).
    /// \param[in]  count   Count of coils (bits).
    /// \param[out] values  Pointer to the output buffer (bit array) where the read values are stored.
    /// \return The result `Modbus::StatusCode` of the operation. Default implementation returns `Status_BadIllegalFunction`.
    virtual Modbus::StatusCode readCoils(uint8_t unit, uint16_t offset, uint16_t count, void *values);
#endif // MBF_READ_COILS_DISABLE

#ifndef MBF_READ_DISCRETE_INPUTS_DISABLE
    /// \details Function for read digital inputs (1x bits).
    /// \param[in]  unit    Address of the remote Modbus device.
    /// \param[in]  offset  Starting offset (0-based).
    /// \param[in]  count   Count of inputs (bits).
    /// \param[out] values  Pointer to the output buffer (bit array) where the read values are stored.
    /// \return The result `Modbus::StatusCode` of the operation. Default implementation returns `Status_BadIllegalFunction`.
    virtual Modbus::StatusCode readDiscreteInputs(uint8_t unit, uint16_t offset, uint16_t count, void *values);
#endif // MBF_READ_DISCRETE_INPUTS_DISABLE

#ifndef MBF_READ_HOLDING_REGISTERS_DISABLE
    /// \details Function for read holding (output) 16-bit registers (4x regs).
    /// \param[in]  unit    Address of the remote Modbus device.
    /// \param[in]  offset  Starting offset (0-based).
    /// \param[in]  count   Count of registers.
    /// \param[out] values  Pointer to the output buffer (bit array) where the read values are stored.
    /// \return The result `Modbus::StatusCode` of the operation. Default implementation returns `Status_BadIllegalFunction`.
    virtual Modbus::StatusCode readHoldingRegisters(uint8_t unit, uint16_t offset, uint16_t count, uint16_t *values);
#endif // MBF_READ_HOLDING_REGISTERS_DISABLE

#ifndef MBF_READ_INPUT_REGISTERS_DISABLE
    /// \details Function for read input 16-bit registers (3x regs).
    /// \param[in]  unit    Address of the remote Modbus device.
    /// \param[in]  offset  Starting offset (0-based).
    /// \param[in]  count   Count of registers.
    /// \param[out] values  Pointer to the output buffer (bit array) where the read values are stored.
    /// \return The result `Modbus::StatusCode` of the operation. Default implementation returns `Status_BadIllegalFunction`.
    virtual Modbus::StatusCode readInputRegisters(uint8_t unit, uint16_t offset, uint16_t count, uint16_t *values);
#endif // MBF_READ_INPUT_REGISTERS_DISABLE

#ifndef MBF_WRITE_SINGLE_COIL_DISABLE
    /// \details Function for write one separate discrete output (0x coil).
    /// \param[in]  unit    Address of the remote Modbus device.
    /// \param[in]  offset  Starting offset (0-based).
    /// \param[in]  value   Boolean value to be set.
    /// \return The result `Modbus::StatusCode` of the operation. Default implementation returns `Status_BadIllegalFunction`.
    virtual Modbus::StatusCode writeSingleCoil(uint8_t unit, uint16_t offset, bool value);
#endif // MBF_WRITE_SINGLE_COIL_DISABLE

#ifndef MBF_WRITE_SINGLE_REGISTER_DISABLE
    /// \details Function for write one separate 16-bit holding register (4x).
    /// \param[in]  unit    Address of the remote Modbus device.
    /// \param[in]  offset  Starting offset (0-based).
    /// \param[in]  value   16-bit unsigned integer value to be set.
    /// \return The result `Modbus::StatusCode` of the operation. Default implementation returns `Status_BadIllegalFunction`.
    virtual Modbus::StatusCode writeSingleRegister(uint8_t unit, uint16_t offset, uint16_t value);
#endif // MBF_WRITE_SINGLE_REGISTER_DISABLE

#ifndef MBF_READ_EXCEPTION_STATUS_DISABLE
    /// \details Function to read ExceptionStatus.
    /// \param[in]  unit    Address of the remote Modbus device.
    /// \param[out] status  Pointer to the byte (bit array) where the exception status is stored.
    /// \return The result `Modbus::StatusCode` of the operation. Default implementation returns `Status_BadIllegalFunction`.
    virtual Modbus::StatusCode readExceptionStatus(uint8_t unit, uint8_t *status);
#endif // MBF_READ_EXCEPTION_STATUS_DISABLE

#ifndef MBF_DIAGNOSTICS_DISABLE

#ifndef MBF_DIAGNOSTICS_RETURN_QUERY_DATA_DISABLE
    /// \details Diagnostics subfunction provides an echo of the supplied data.
    /// \param[in]  unit       Address of the remote Modbus device.
    /// \param[in]  insize     Size of the input buffer (in bytes).
    /// \param[in]  indata     Pointer to the buffer where the input (request) data is stored.
    /// \param[in]  maxOutsize Maximum size of the buffer (in bytes) where the output data is stored.
    /// \param[out] outdata    Pointer to the buffer where the output data is stored.
    /// \param[out] outsize    Size of the buffer (in bytes) where the output data is stored.
    /// \return The result `Modbus::StatusCode` of the operation.
    virtual Modbus::StatusCode diagnosticsReturnQueryData(uint8_t unit, const void *indata, uint8_t insize, void *outdata, uint8_t *outsize);
#endif // MBF_DIAGNOSTICS_RETURN_QUERY_DATA_DISABLE

#ifndef MBF_DIAGNOSTICS_RESTART_COMMUNICATIONS_OPTION_DISABLE
    /// \details Diagnostics subfunction restart communication and clears all of device's event counters.
    /// \param[in]  unit          Address of the remote Modbus device.
    /// \param[in]  clearEventLog Clear Communications Event Log.
    /// \return The result `Modbus::StatusCode` of the operation.
    virtual Modbus::StatusCode diagnosticsRestartCommunicationsOption(uint8_t unit, bool clearEventLog);
#endif // MBF_DIAGNOSTICS_RESTART_COMMUNICATIONS_OPTION_DISABLE

#ifndef MBF_DIAGNOSTICS_RETURN_DIAGNOSTIC_REGISTER_DISABLE
    /// \details Diagnostics subfunction returns contents of the remote device’s 16–bit diagnostic register.
    /// \param[in]  unit          Address of the remote Modbus device.
    /// \param[out] value         Pointer to the 16-bit value where the diagnostic register contents are stored.
    /// \return The result `Modbus::StatusCode` of the operation.
    virtual Modbus::StatusCode diagnosticsReturnDiagnosticRegister(uint8_t unit, uint16_t *value);
#endif // MBF_DIAGNOSTICS_RETURN_DIAGNOSTIC_REGISTER_DISABLE

#ifndef MBF_DIAGNOSTICS_CHANGE_ASCII_INPUT_DELIMITER_DISABLE
    /// \details Diagnostics subfunction sets the character `delimiter` as the end of message delimiter 
    /// for future messages (replacing the default LF character).
    /// \param[in]  unit      Address of the remote Modbus device.
    /// \param[in]  delimiter Character to be set as the end of message delimiter.
    /// \return The result `Modbus::StatusCode` of the operation.
    virtual Modbus::StatusCode diagnosticsChangeAsciiInputDelimiter(uint8_t unit, char delimiter);
#endif // MBF_DIAGNOSTICS_CHANGE_ASCII_INPUT_DELIMITER_DISABLE

#ifndef MBF_DIAGNOSTICS_FORCE_LISTEN_ONLY_MODE_DISABLE
    /// \details Diagnostics subfunction forces the addressed remote device to its Listen Only Mode for MODBUS communications.
    /// \param[in]  unit Address of the remote Modbus device.
    /// \return The result `Modbus::StatusCode` of the operation.
    virtual Modbus::StatusCode diagnosticsForceListenOnlyMode(uint8_t unit);
#endif // MBF_DIAGNOSTICS_FORCE_LISTEN_ONLY_MODE_DISABLE

#ifndef MBF_DIAGNOSTICS_CLEAR_COUNTERS_AND_DIAGNOSTIC_REGISTER_DISABLE
    /// \details Diagnostics subfunction clear all counters and the diagnostic register.
    /// \param[in]  unit Address of the remote Modbus device.
    /// \return The result `Modbus::StatusCode` of the operation.
    virtual Modbus::StatusCode diagnosticsClearCountersAndDiagnosticRegister(uint8_t unit);
#endif // MBF_DIAGNOSTICS_CLEAR_COUNTERS_AND_DIAGNOSTIC_REGISTER_DISABLE

#ifndef MBF_DIAGNOSTICS_RETURN_BUS_MESSAGE_COUNT_DISABLE
    /// \details Diagnostics subfunction returns the quantity of messages that the remote device has detected
    /// on the communications system since its last restart, clear counters operation, or power –up.
    /// \param[in]  unit  Address of the remote Modbus device.
    /// \param[out] count Total message count.
    /// \return The result `Modbus::StatusCode` of the operation.
    virtual Modbus::StatusCode diagnosticsReturnBusMessageCount(uint8_t unit, uint16_t *count);
#endif // MBF_DIAGNOSTICS_RETURN_BUS_MESSAGE_COUNT_DISABLE

#ifndef MBF_DIAGNOSTICS_RETURN_BUS_COMMUNICATION_ERROR_COUNT_DISABLE
    /// \details Diagnostics subfunction returns the quantity of CRC errors encountered by the remote device
    /// since its last restart, clear counters operation, or power–up.
    /// \param[in]  unit  Address of the remote Modbus device.
    /// \param[out] count CRC Error Count.
    /// \return The result `Modbus::StatusCode` of the operation.
    virtual Modbus::StatusCode diagnosticsReturnBusCommunicationErrorCount(uint8_t unit, uint16_t *count);
#endif // MBF_DIAGNOSTICS_RETURN_BUS_COMMUNICATION_ERROR_COUNT_DISABLE

#ifndef MBF_DIAGNOSTICS_RETURN_BUS_EXCEPTION_ERROR_COUNT_DISABLE
    /// \details Diagnostics subfunction returns the quantity of MODBUS exception responses returned by the
    /// remote device since its last restart, clear counters operation, or power–up.
    /// \param[in]  unit  Address of the remote Modbus device.
    /// \param[out] count Exception Error Count.
    /// \return The result `Modbus::StatusCode` of the operation.
    virtual Modbus::StatusCode diagnosticsReturnBusExceptionErrorCount(uint8_t unit, uint16_t *count);
#endif // MBF_DIAGNOSTICS_RETURN_BUS_EXCEPTION_ERROR_COUNT_DISABLE

#ifndef MBF_DIAGNOSTICS_RETURN_SERVER_MESSAGE_COUNT_DISABLE
    /// \details Diagnostics subfunction returns the quantity of messages addressed to the remote device, or
    /// broadcast, that the remote device has processed since its last restart, clear counters operation, or power–up.
    /// \param[in]  unit  Address of the remote Modbus device.
    /// \param[out] count Server Message Count.
    /// \return The result `Modbus::StatusCode` of the operation.
    virtual Modbus::StatusCode diagnosticsReturnServerMessageCount(uint8_t unit, uint16_t *count);
#endif // MBF_DIAGNOSTICS_RETURN_SERVER_MESSAGE_COUNT_DISABLE

#ifndef MBF_DIAGNOSTICS_RETURN_SERVER_NO_RESPONSE_COUNT_DISABLE
    /// \details Diagnostics subfunction returns the quantity of messages addressed to the remote device for
    /// which it has returned no response (neither a normal response nor an exception response),
    /// since its last restart, clear counters operation, or power–up.
    /// \param[in]  unit  Address of the remote Modbus device.
    /// \param[out] count Server No Response Count.
    /// \return The result `Modbus::StatusCode` of the operation.
    virtual Modbus::StatusCode diagnosticsReturnServerNoResponseCount(uint8_t unit, uint16_t *count);
#endif // MBF_DIAGNOSTICS_RETURN_SERVER_NO_RESPONSE_COUNT_DISABLE

#ifndef MBF_DIAGNOSTICS_RETURN_SERVER_NAK_COUNT_DISABLE
    /// \details Diagnostics subfunction returns the quantity of messages addressed to the remote device for
    /// which it returned a Negative Acknowledge (NAK) exception response, since its last restart,
    /// clear counters operation, or power–up.
    /// \param[in]  unit  Address of the remote Modbus device.
    /// \param[out] count Server NAK Count.
    /// \return The result `Modbus::StatusCode` of the operation.
    virtual Modbus::StatusCode diagnosticsReturnServerNAKCount(uint8_t unit, uint16_t *count);
#endif // MBF_DIAGNOSTICS_RETURN_SERVER_NAK_COUNT_DISABLE

#ifndef MBF_DIAGNOSTICS_RETURN_SERVER_BUSY_COUNT_DISABLE
    /// \details Diagnostics subfunction returns the quantity of messages addressed to the remote device for
    /// which it returned a Server Device Busy exception response, since its last restart, clear
    /// counters operation, or power–up.
    /// \param[in]  unit  Address of the remote Modbus device.
    /// \param[out] count Server Device Busy Count.
    /// \return The result `Modbus::StatusCode` of the operation.
    virtual Modbus::StatusCode diagnosticsReturnServerBusyCount(uint8_t unit, uint16_t *count);
#endif // MBF_DIAGNOSTICS_RETURN_SERVER_BUSY_COUNT_DISABLE

#ifndef MBF_DIAGNOSTICS_RETURN_SERVER_CHARACTER_OVERRUN_COUNT_DISABLE
    /// \details Diagnostics subfunction returns the quantity of messages addressed to the remote device that
    /// it could not handle due to a character overrun condition, since its last restart, clear counters
    /// operation, or power–up. A character overrun is caused by data characters arriving at the port
    /// faster than they can be stored, or by the loss of a character due to a hardware malfunction.
    /// \param[in]  unit  Address of the remote Modbus device.
    /// \param[out] count Server Character Overrun Count.
    /// \return The result `Modbus::StatusCode` of the operation.
    virtual Modbus::StatusCode diagnosticsReturnBusCharacterOverrunCount(uint8_t unit, uint16_t *count);
#endif // MBF_DIAGNOSTICS_RETURN_SERVER_CHARACTER_OVERRUN_COUNT_DISABLE

#ifndef MBF_DIAGNOSTICS_CLEAR_OVERRUN_COUNTER_AND_FLAG_DISABLE
    /// \details Diagnostics subfunction clears the overrun error counter and reset the error flag.
    /// \param[in]  unit  Address of the remote Modbus device.
    /// \return The result `Modbus::StatusCode` of the operation.
    virtual Modbus::StatusCode diagnosticsClearOverrunCounterAndFlag(uint8_t unit);
#endif // MBF_DIAGNOSTICS_CLEAR_OVERRUN_COUNTER_AND_FLAG_DISABLE

#ifndef MBF_GET_COMM_EVENT_COUNTER_DISABLE
    /// \details Function is used to get a status word and an event count from the remote device's communication event counter.
    /// \param[in]  unit        Address of the remote Modbus device.
    /// \param[out] status      Returned status register.
    /// \param[out] eventCount  Returned event counter register.
    /// \return The result `Modbus::StatusCode` of the operation. Default implementation returns `Status_BadIllegalFunction`.
    virtual Modbus::StatusCode getCommEventCounter(uint8_t unit, uint16_t *status, uint16_t *eventCount);
#endif // MBF_GET_COMM_EVENT_COUNTER_DISABLE

#endif // MBF_DIAGNOSTICS_DISABLE

#ifndef MBF_GET_COMM_EVENT_LOG_DISABLE
    /// \details Function is used to get a status word and an event count from the remote device's communication event counter.
    /// \param[in]  unit          Address of the remote Modbus device.
    /// \param[out] status        Returned status word.
    /// \param[out] eventCount    Returned event counter.
    /// \param[out] messageCount  Returned message counter.
    /// \param[out] eventBuff     Pointer to the buffer where the output events (bytes) is stored.
    /// \param[out] eventBuffSize Size of the buffer where the output events (bytes) is stored.
    /// \return The result `Modbus::StatusCode` of the operation. Default implementation returns `Status_BadIllegalFunction`.
    virtual Modbus::StatusCode getCommEventLog(uint8_t unit, uint16_t *status, uint16_t *eventCount, uint16_t *messageCount, void *eventBuff, uint8_t *eventBuffSize);
#endif // MBF_GET_COMM_EVENT_LOG_DISABLE

#ifndef MBF_WRITE_MULTIPLE_COILS_DISABLE
    /// \details Function for write coils (discrete outputs, 1-bit values) (0x data).
    /// \param[in]  unit    Address of the remote Modbus device.
    /// \param[in]  offset  Starting offset (0-based).
    /// \param[in]  count   Count of coils (bits).
    /// \param[in]  values  Pointer to the input buffer (bit array) which values must be written.
    /// \return The result `Modbus::StatusCode` of the operation. Default implementation returns `Status_BadIllegalFunction`.
    virtual Modbus::StatusCode writeMultipleCoils(uint8_t unit, uint16_t offset, uint16_t count, const void *values);
#endif // MBF_WRITE_MULTIPLE_COILS_DISABLE

#ifndef MBF_WRITE_MULTIPLE_REGISTERS_DISABLE
    /// \details Function for write holding (output) 16-bit registers (4x regs).
    /// \param[in]  unit    Address of the remote Modbus device.
    /// \param[in]  offset  Starting offset (0-based).
    /// \param[in]  count   Count of registers.
    /// \param[in]  values  Pointer to the input buffer which values must be written.
    /// \return The result `Modbus::StatusCode` of the operation. Default implementation returns `Status_BadIllegalFunction`.
    virtual Modbus::StatusCode writeMultipleRegisters(uint8_t unit, uint16_t offset, uint16_t count, const uint16_t *values);
#endif // MBF_WRITE_MULTIPLE_REGISTERS_DISABLE

#ifndef MBF_REPORT_SERVER_ID_DISABLE
    /// \details Function to read the description of the type, the current status, and other information specific to a remote device.
    /// \param[in]  unit        Address of the remote Modbus device.
    /// \param[in]  data        Pointer to the output buffer where the read data are stored.
    /// \param[in]  dataSize    Count of bytes returned.
    /// \return The result `Modbus::StatusCode` of the operation. Default implementation returns `Status_BadIllegalFunction`.
    virtual Modbus::StatusCode reportServerID(uint8_t unit, void *data, uint8_t *dataSize);
#endif // MBF_REPORT_SERVER_ID_DISABLE

#ifndef MBF_READ_FILE_RECORD_DISABLE
    /// \details Function is used to read one or more file records from a remote device.
    /// Request and response payloads contain File Record sub-requests/sub-responses as defined by MODBUS specification.
    /// \param[in]  unit          Address of the remote Modbus device.
    /// \param[in]  records       Pointer to array of `Modbus::FileRecord` structures representing the file records to read.
    /// \param[in]  recordsCount  Count of file records to read.
    /// \param[out] outData       Pointer to response payload buffer (File Record sub-responses).
    /// \param[out] outSize       Returned count of read bytes within `outData` buffer (can be nullptr if not needed).
    /// \return The result `Modbus::StatusCode` of the operation. Default implementation returns `Status_BadIllegalFunction`.
    virtual Modbus::StatusCode readFileRecord(uint8_t unit, const Modbus::FileRecord *records, uint8_t recordsCount, void *outData, uint8_t *outSize = nullptr);
#endif // MBF_READ_FILE_RECORD_DISABLE

#ifndef MBF_WRITE_FILE_RECORD_DISABLE
    /// \details Function is used to write one or more file records to a remote device.
    /// Request and response payloads contain File Record sub-requests/sub-responses as defined by MODBUS specification.
    /// \param[in]  unit          Address of the remote Modbus device.
    /// \param[in]  records       Pointer to array of `Modbus::FileRecord` structures representing the file records to write.
    /// \param[in]  recordsCount  Count of file records to write.
    /// \param[in]  inData        Pointer to input payload buffer (File Record sub-requests).
    /// \param[out] inSize        Returned count of written bytes. Can be nullptr if not needed.
    /// \return The result `Modbus::StatusCode` of the operation. Default implementation returns `Status_BadIllegalFunction`.
    virtual Modbus::StatusCode writeFileRecord(uint8_t unit, const Modbus::FileRecord *records, uint8_t recordsCount, const void *inData, uint8_t *inSize = nullptr);
#endif // MBF_WRITE_FILE_RECORD_DISABLE

#ifndef MBF_MASK_WRITE_REGISTER_DISABLE
    /// \details Function is used to modify the contents of a specified holding register using a
    /// combination of an AND mask, an OR mask, and the register's current contents.
    /// The function’s algorithm is:
    /// `Result = (Current Contents AND And_Mask) OR (Or_Mask AND (NOT And_Mask))`
    /// \param[in]  unit    Address of the remote Modbus device.
    /// \param[in]  offset  Starting offset (0-based).
    /// \param[in]  andMask 16-bit unsigned integer value AND mask.
    /// \param[in]  orMask  16-bit unsigned integer value OR mask.
    /// \return The result `Modbus::StatusCode` of the operation. Default implementation returns `Status_BadIllegalFunction`.
    virtual Modbus::StatusCode maskWriteRegister(uint8_t unit, uint16_t offset, uint16_t andMask, uint16_t orMask);
#endif // MBF_MASK_WRITE_REGISTER_DISABLE

#ifndef MBF_READ_WRITE_MULTIPLE_REGISTERS_DISABLE
    /// \details This function code performs a combination of one read operation and one write operation in a single MODBUS transaction.
    /// \param[in]  unit        Address of the remote Modbus device.
    /// \param[in]  readOffset  Starting offset for read(0-based).
    /// \param[in]  readCount   Count of registers to read.
    /// \param[out] readValues  Pointer to the output buffer which values must be read.
    /// \param[in]  writeOffset Starting offset for write(0-based).
    /// \param[in]  writeCount  Count of registers to write.
    /// \param[in]  writeValues Pointer to the input buffer which values must be written.
    /// \return The result `Modbus::StatusCode` of the operation. Default implementation returns `Status_BadIllegalFunction`.
    virtual Modbus::StatusCode readWriteMultipleRegisters(uint8_t unit, uint16_t readOffset, uint16_t readCount, uint16_t *readValues, uint16_t writeOffset, uint16_t writeCount, const uint16_t *writeValues);
#endif // MBF_READ_WRITE_MULTIPLE_REGISTERS_DISABLE

#ifndef MBF_READ_FIFO_QUEUE_DISABLE
    /// \details Function for read the contents of a First-In-First-Out (FIFO) queue of register in a remote device.
    /// \param[in]  unit    Address of the remote Modbus device.
    /// \param[in]  fifoadr Address of FIFO (0-based).
    /// \param[out] values  Pointer to the output buffer where the read values are stored.
    /// \param[out] count   Count of registers in `values` buffer (size of queue).
    /// \return The result `Modbus::StatusCode` of the operation. Default implementation returns `Status_BadIllegalFunction`.
    virtual Modbus::StatusCode readFIFOQueue(uint8_t unit, uint16_t fifoadr, uint16_t *values, uint16_t *count);
#endif // MBF_READ_FIFO_QUEUE_DISABLE

#ifndef MBF_ENCAPSULATED_INTERFACE_TRANSPORT_DISABLE

#ifndef MBF_MEI_READ_DEVICE_IDENTIFICATION_DISABLE
    /// \details Function for Read Device Identification, FC43 (0x2B), MEI type 14 (0x0E).
    /// Reads identity objects (vendor name, product code, revision, etc.) from a remote device.
    /// The response is returned as raw bytes (objectId, objectData) —
    /// the caller is responsible for parsing the TLV (Type-Length-Value)
    /// object list from the response payload.
    /// \param[in]  unit            Address of the remote Modbus device.
    /// \param[in]  readDevId       Read Device ID code: 1=Basic, 2=Regular, 3=Extended, 4=Specific.
    /// \param[in]  objectId        Starting object ID to read from (0x00-0xFF).
    /// \param[out] data            Pointer to output buffer for raw MEI response data.
    ///                             Buffer must be at least MB_VALUE_BUFF_SZ bytes.
    /// \param[out] dataSize        Number of bytes written into data buffer.
    /// \param[out] numberOfObjects Number of objects returned in the response. Can be nullptr if not needed.
    /// \param[out] conformityLevel Conformity level of the device. Can be nullptr if not needed.
    /// \param[out] moreFollows     Indicates if more objects follow in subsequent responses. Can be nullptr if not needed.
    /// \param[out] nextObjectId    The next object ID to read from in subsequent responses. Can be nullptr if not needed.
    /// \return The result `Modbus::StatusCode` of the operation. Default implementation returns `Status_BadIllegalFunction`.
    virtual Modbus::StatusCode readDeviceIdentification(uint8_t unit, uint8_t readDeviceId, uint8_t objectId, void *data, uint8_t *dataSize, uint8_t *numberOfObjects = nullptr, uint8_t *conformityLevel = nullptr, bool *moreFollows = nullptr, uint8_t *nextObjectId = nullptr);

#endif // MBF_MEI_READ_DEVICE_IDENTIFICATION_DISABLE

#endif // MBF_ENCAPSULATED_INTERFACE_TRANSPORT_DISABLE

};

// --------------------------------------------------------------------------------------------------------
// ------------------------------------------- Modbus namespace -------------------------------------------
// --------------------------------------------------------------------------------------------------------                 

/// Main Modbus namespace. Contains classes, functions and constants to work with Modbus-protocol.
namespace Modbus {

/*! \brief `Defaults` class constain default settings values for `ModbusTcpPort`.
*/
struct MODBUS_EXPORT NetDefaults
{
    const Modbus::Char *host   ; ///< Default setting 'TCP host name (DNS or IP address)' (for client port)
    const Modbus::Char *ipaddr ; ///< Default setting 'TCP host name (DNS or IP address)' (for server port)
    const uint16_t      port   ; ///< Default setting 'TCP port number' for the listening server
    const uint32_t      timeout; ///< Default setting for the read timeout of every single conncetion
    const uint32_t      maxconn; ///< Default setting for the maximum number of simultaneous connections to the server

    ///  \details Constructor of the class.
    NetDefaults();

    /// \details Returns a reference to the global default value object.
    static const NetDefaults &instance();
};

/*! \brief Holds the default values of the settings.
*/
struct MODBUS_EXPORT SerialDefaults
{
    const Modbus::Char       *portName        ; ///< Default value for the serial port name 
    const int32_t             baudRate        ; ///< Default value for the serial port's baud rate
    const int8_t              dataBits        ; ///< Default value for the serial port's data bits
    const Modbus::Parity      parity          ; ///< Default value for the serial port's patiry
    const Modbus::StopBits    stopBits        ; ///< Default value for the serial port's stop bits
    const Modbus::FlowControl flowControl     ; ///< Default value for the serial port's flow control
    const uint32_t            timeoutFirstByte; ///< Default value for the serial port's timeout waiting first byte of packet
    const uint32_t            timeoutInterByte; ///< Default value for the serial port's timeout waiting next byte of packet

    /// \details Constructor ot the class.
    SerialDefaults();
    
    /// \details Returns a reference to the global `ModbusSerialPort::Defaults` object.
    static const SerialDefaults &instance();
};

/// \brief Modbus::String class for strings
typedef std::string String;

/// \brief Modbus::List template class
template <class T>
using List = std::list<T>;

/// \details Returns string representation of the last error
MODBUS_EXPORT String getLastErrorText();

/// \details Returns trim white spaces from the left and right side of the string `str`
MODBUS_EXPORT String trim(const String &str);

/// \details Convert integer value to binary string representation withleading zeroes
/// for `c`-count binary digits
template<class StringT, class T>
StringT toBinString(T value, int c)
{
    StringT res(c, '0');
    while (value && c > 0)
    {
        res[--c] = '0' + static_cast<char>(value & 1);
        value >>= 1;
    }
    return res;
}

/// \details Convert integer value to binary string representation withleading zeroes.
template<class StringT, class T>
StringT toBinString(T value)
{
    int c = sizeof(value) * MB_BYTE_SZ_BITES;
    StringT res(c, '0');
    while (value)
    {
        res[--c] = '0' + static_cast<char>(value & 1);
        value >>= 1;
    }
    return res;
}

/// \details Convert integer value to oct string representation withleading zeroes
/// for `c`-count oct digits
template<class StringT, class T>
StringT toOctString(T value, int c)
{
    StringT res(c, '0');
    while (value && c > 0)
    {
        res[--c] = '0' + static_cast<char>(value & 7);
        value >>= 3;
    }
    return res;
}

/// \details Convert integer value to oct string representation withleading zeroes.
template<class StringT, class T>
StringT toOctString(T value)
{
    int c = (sizeof(value) * MB_BYTE_SZ_BITES + 2) / 3;
    StringT res(c, '0');
    while (value)
    {
        res[--c] = '0' + static_cast<char>(value & 7);
        value >>= 3;
    }
    return res;
}

/// \details Convert integer value to hexadecimal string representation withleading zeroes
/// for `c`-count hexadecimal digits
template<class StringT, class T>
StringT toHexString(T value, int c)
{
    StringT res(c, '0');
    T v;
    while (value && c > 0)
    {
        v = value & 0xF;
        if (v < 10)
            res[--c] = '0' + static_cast<char>(v);
        else
            res[--c] = 'A' - 10 + static_cast<char>(v);
        value >>= 4;
    }
    return res;
}

/// \details Convert integer value to hex string representation with upper case and leading zeroes.
template<class StringT, class T>
StringT toHexString(T value)
{
    int c = sizeof(value) * 2;
    StringT res(c, '0');
    T v;
    while (value)
    {
        v = value & 0xF;
        if (v < 10)
            res[--c] = '0' + static_cast<char>(v);
        else
            res[--c] = 'A' - 10 + static_cast<char>(v);
        value >>= 4;
    }
    return res;
}

/// \details Convert integer value to dec string representation.
template<class StringT, class T>
StringT toDecString(T value)
{
    using CharT = typename StringT::value_type;
    const size_t sz = sizeof(T)*3+1;
    CharT buffer[sz];
    buffer[sz-1] = '\0';
    CharT *ptr = &buffer[sz-1];
    do
    {
        --ptr;
        T v = value % 10;
        ptr[0] = ('0' + static_cast<char>(v));
        value /= 10;
    }
    while (value);
    return StringT(ptr);
}

/// \details Convert integer value to dec string representation
/// for `c`-count symbols with left digits filled with `fillChar`.
template<class StringT, class T>
StringT toDecString(T value, int c, char fillChar = '0')
{
    StringT res(c, fillChar);
    do
    {
        T v = value % 10;
        res[--c] = ('0' + static_cast<char>(v));
        value /= 10;
    }
    while (value && c);
    return res;
}

/// \details Returns true if string `s` starts with `prefix`.
template <typename StringT>
bool startsWith(const StringT& s, const char* prefix)
{
    if (!prefix)
        return false;

    using CharT = typename StringT::value_type;

    size_t prefixLen = std::char_traits<char>::length(prefix);
    if (prefixLen > static_cast<size_t>(s.size()))
        return false;

    auto it = s.begin();
    for (size_t i = 0; i < prefixLen; ++i, ++it)
    {
        if (static_cast<CharT>(prefix[i]) != *it)
            return false;
    }
    return true;
}

/// \details Returns value of decimal digit [0-9] for ASCII code `ch`
/// or -1 if the value cannot be converted.
inline int decDigitValue(int ch)
{
    switch (ch)
    {
    case '0':case '1':case '2':case '3':case '4':case '5':case '6':case '7':case '8':case '9':
        return ch-'0';
    default:
        return -1;
    }
}

/// \details Returns value of hex digit [0-15] for ASCII code `ch`.
/// or -1 if the value cannot be converted.
inline int hexDigitValue(int ch)
{
    switch (ch)
    {
    case '0':case '1':case '2':case '3':case '4':case '5':case '6':case '7':case '8':case '9':
        return ch-'0';
    case 'A':case 'B':case 'C':case 'D':case 'E':case 'F':
        return ch-'A'+10;
    case 'a':case 'b':case 'c':case 'd':case 'e':case 'f':
        return ch-'a'+10;
    default:
        return -1;
    }
}

#ifdef QT_CORE_LIB

/// \details Same as `decDigitValue(int ch)` but for `QChar` type.
inline int decDigitValue(QChar ch) { return decDigitValue(ch.toLatin1()); }

/// \details Same as `hexDigitValue(int ch)` but for `QChar` type.
inline int hexDigitValue(QChar ch) { return hexDigitValue(ch.toLatin1()); }

#endif // QT_CORE_LIB

/// \details Convert interger value to Modbus::String
/// \returns Returns new Modbus::String value
inline String toModbusString(int val) { return std::to_string(val); }

/// \details Make string representation of bytes array and separate bytes by space
MODBUS_EXPORT String bytesToString(const uint8_t* buff, uint32_t count);

/// \details Make string representation of ASCII array and separate bytes by space
MODBUS_EXPORT String asciiToString(const uint8_t* buff, uint32_t count);

/// \details Return list of names of available serial ports
MODBUS_EXPORT List<String> availableSerialPorts();

/// \details Return list of baud rates
MODBUS_EXPORT List<int32_t> availableBaudRate();

/// \details Return list of data bits
MODBUS_EXPORT List<int8_t> availableDataBits();

/// \details Return list of `Parity` values
MODBUS_EXPORT List<Parity> availableParity();

/// \details Return list of `StopBits` values
MODBUS_EXPORT List<StopBits> availableStopBits();

/// \details Return list of `FlowControl` values
MODBUS_EXPORT List<FlowControl> availableFlowControl();

/// \details Convert string like "1,3-8,10" to unit map bit array
/// Returns true if success, false otherwise
MODBUS_EXPORT bool fillUnitMap(const Modbus::Char *s, void *unitmap);

/// \details Overloaded function
inline bool fillUnitMap(const String &s, void *unitmap) { return fillUnitMap(s.data(), unitmap); }

/// \details Return unit map bit array string repr like "1,3-8,10"
MODBUS_EXPORT String unitMapToString(const void *unitmap);

/// \details Function for creation `ModbusPort` with defined parameters:
/// \param[in]  type        Protocol type: ASC, RTU, TCP, UDP, ASCvTCP, RTUvTCP, ASCvUDP, ASCvUDP.
/// \param[in]  settings    For TCP must be pointer: `NetSettings*`, `SerialSettings*` otherwise.
/// \param[in]  blocking    If true blocking will be set, non blocking otherwise.
MODBUS_EXPORT ModbusPort *createPort(ProtocolType type, const void *settings, bool blocking);

#ifndef MB_CLIENT_DISABLE
/// \details Function for creation `ModbusClientPort` with defined parameters:
/// \param[in]  type        Protocol type: ASC, RTU, TCP, UDP, ASCvTCP, RTUvTCP, ASCvUDP, ASCvUDP.
/// \param[in]  settings    For TCP must be pointer: `NetSettings*`, `SerialSettings*` otherwise.
/// \param[in]  blocking    If true blocking will be set, non blocking otherwise.
MODBUS_EXPORT ModbusClientPort *createClientPort(ProtocolType type, const void *settings, bool blocking);
#endif // MB_CLIENT_DISABLE

#ifndef MB_SERVER_DISABLE

/// \details Function for creation `ModbusServerPort` for network (server) with defined parameters:
/// \param[in]  device      Pointer to the `ModbusInterface` implementation to which all requests for Modbus functions are forwarded.
/// \param[in]  type        Protocol type: TCP, ASCvTCP, RTUvTCP.
/// \param[in]  settings    Pointer to the `NetSettings` structure.
/// \param[in]  blocking    If true blocking will be set, non blocking otherwise.
MODBUS_EXPORT ModbusServerPort *createServer(ModbusInterface *device, ProtocolType type, const NetSettings *settings, bool blocking);

/// \details Function for creation `ModbusServerPort` with defined parameters:
/// \param[in]  device      Pointer to the `ModbusInterface` implementation to which all requests for Modbus functions are forwarded.
/// \param[in]  type        Protocol type: ASC, RTU, TCP, UDP, ASCvTCP, RTUvTCP, ASCvUDP, ASCvUDP.
/// \param[in]  settings    For TCP must be pointer: `NetSettings*`, `SerialSettings*` otherwise.
/// \param[in]  blocking    If true blocking will be set, non blocking otherwise.
MODBUS_EXPORT ModbusServerPort *createServerPort(ModbusInterface *device, ProtocolType type, const void *settings, bool blocking);

#endif // MB_SERVER_DISABLE

/// \details Overloaded function
inline StatusCode readMemRegs(uint32_t offset, uint32_t count, void *values, const void *memBuff, uint32_t memRegCount)
{
    return readMemRegs(offset, count , values, memBuff, memRegCount, nullptr);
}

/// \details Overloaded function
inline StatusCode writeMemRegs(uint32_t offset, uint32_t count, const void *values, void *memBuff, uint32_t memRegCount)
{
    return writeMemRegs(offset, count , values, memBuff, memRegCount, nullptr);
}

/// \details Overloaded function
inline StatusCode readMemBits(uint32_t offset, uint32_t count, void *values, const void *memBuff, uint32_t memBitCount)
{
    return readMemBits(offset, count , values, memBuff, memBitCount, nullptr);
}

/// \details Overloaded function
inline StatusCode writeMemBits(uint32_t offset, uint32_t count, const void *values, void *memBuff, uint32_t memBitCount)
{
    return writeMemBits(offset, count , values, memBuff, memBitCount, nullptr);
}


#ifndef MB_ADDRESS_CLASS_DISABLE

/// \brief IEC 61131-3 prefix for coils (0x addresses)
#define sIEC61131Prefix0x "%Q"
/// \brief IEC 61131-3 prefix for discrete inputs (1x addresses)
#define sIEC61131Prefix1x "%I"
/// \brief IEC 61131-3 prefix for input registers (3x addresses)
#define sIEC61131Prefix3x "%IW"
/// \brief IEC 61131-3 prefix for holding registers (4x addresses)
#define sIEC61131Prefix4x "%MW"
/// \brief IEC 61131-3 suffix character for hexadecimal notation
#define cIEC61131SuffixHex 'h'
/// \brief IEC 61131-3 separator
#define cIEC61131Separator '.'


/// \brief Modbus Data Address class. Represents Modbus Data Address.

/// \details `Address` class is used to represent Modbus Data Address. It contains memory type and offset.
/// E.g. `Address(Modbus::Memory_4x, 0)` creates `400001` standard address.
/// E.g. `Address(400001)` creates `Address` with type `Modbus::Memory_4x` and offset `0`, and
/// `Address(1)` creates `Address` with type `Modbus::Memory_0x` and offset `0`.
/// Class provides convertions from/to String using template methods for this.
/// `template <class StringT>` - `StringT` can be `std::basic_string` or `QString`.
class Address
{
public:
    /// \brief Type of Modbus Data Address notation.
    enum Notation
    {
        Notation_Default    , ///< Default notation which is equal to Modbus notation
        Notation_Modbus     , ///< Standard Modbus address notation like `000001`, `100001`, `300001`, `400001`
        Notation_IEC61131   , ///< IEC-61131 address notation like `%%Q0`, `%%I0`, `%%IW0`, `%%MW0`
        Notation_IEC61131Hex  ///< IEC-61131 Hex address notation like `%%Q0000h`, `%%I0000h`, `%%IW0000h`, `%%MW0000h`
    };

public:
    /// \details Defauilt constructor ot the class. Creates invalid Modbus Data Address
    Address() :
          m_type(cTypeUnknown)
        , m_offset(0)
#ifdef MB_ADDRESS_CLASS_BITFIELDS_ENABLE
        , m_bitOffset(0)
        , m_bitOffsetEnabled(0)
        , m_bitFieldLen(0)
        , m_bitFieldLenEnabled(0)
#endif // MB_ADDRESS_CLASS_BITFIELDS_ENABLE
    {
    }

    /// \details Constructor ot the class. E.g. `Address(Modbus::Memory_4x, 0)` creates `400001` standard address.
    Address(Modbus::MemoryType type, uint16_t offset) : 
          m_type(type)
        , m_offset(offset) 
#ifdef MB_ADDRESS_CLASS_BITFIELDS_ENABLE
        , m_bitOffset(0)
        , m_bitOffsetEnabled(0)
        , m_bitFieldLen(0)
        , m_bitFieldLenEnabled(0)
#endif // MB_ADDRESS_CLASS_BITFIELDS_ENABLE
        {
        }

    /// \details Constructor ot the class. E.g. `Address(400001)` creates `Address` with type `Modbus::Memory_4x`
    /// and offset `0`, and `Address(1)` creates `Address` with type `Modbus::Memory_0x` and offset `0`.
    Address(uint32_t adr)
#ifdef MB_ADDRESS_CLASS_BITFIELDS_ENABLE
        : m_bitOffset(0)
        , m_bitOffsetEnabled(0)
        , m_bitFieldLen(0)
        , m_bitFieldLenEnabled(0)
#endif // MB_ADDRESS_CLASS_BITFIELDS_ENABLE
    { 
        this->operator=(adr);
    }

public:
    /// \details Returns `true` if memory type is not `Modbus::Memory_Unknown`, `false` otherwise
    inline bool isValid() const { return m_type != cTypeUnknown; }

    /// \details Returns memory type of Modbus Data Address
    inline Modbus::MemoryType type() const { return isValid() ? static_cast<Modbus::MemoryType>(m_type) : Modbus::Memory_Unknown; }

    /// \details Set memory type of Modbus Data Address
    inline void setType(Modbus::MemoryType type) { m_type = type; }

    /// \details Returns true if memory is coil or discrete input
    inline bool isBit() const { return m_type == Modbus::Memory_0x || m_type == Modbus::Memory_1x; }

    /// \details Returns true if memory is input or holding register
    inline bool isRegister() const { return m_type == Modbus::Memory_3x || m_type == Modbus::Memory_4x; }
 
    /// \details Returns memory offset of Modbus Data Address
    inline uint16_t offset() const { return m_offset; }

    /// \details Set memory offset of Modbus Data Address
    inline void setOffset(uint16_t offset) { m_offset = offset; }

    /// \details Returns memory number (offset+1) of Modbus Data Address
    inline uint32_t number() const { return m_offset+1; }

    /// \details Set memory number of Modbus Data Address
    inline void setNumber(uint16_t number) { m_offset = number-1; }

    /// \details Returns int repr of Modbus Data Address
    /// e.g. `Address(Modbus::Memory_4x, 0)` will be converted to `400001`.
    inline int toInt() const { return (m_type*100000) + number();  }

    /// \details Converts current Modbus Data Address to `quint32`,
    /// e.g. `Address(Modbus::Memory_4x, 0)` will be converted to `400001`.
    inline operator uint32_t () const { return (m_type*100000) + number();  }

#ifdef MB_ADDRESS_CLASS_BITFIELDS_ENABLE
    /// \details 
    inline uint8_t bitOffset() const { return m_bitOffset; }

    /// \details 
    inline void setBitOffset(uint8_t offset) { m_bitOffset = offset; m_bitOffsetEnabled = 1; }

    /// \details 
    inline bool isBitOffsetEnabled() const { return isRegister() && m_bitOffsetEnabled; }

    /// \details 
    inline void setBitOffsetEnabled(bool enable) { m_bitOffsetEnabled = enable; }

    /// \details 
    inline void setBitOffsetDisabled() { setBitOffsetEnabled(false); }

    /// \details 
    inline uint8_t bitFieldLen() const { return m_bitFieldLen+1; }

    /// \details 
    inline void setBitFieldLen(uint8_t len) { m_bitFieldLen = len-1; m_bitFieldLenEnabled = 1; }

    /// \details 
    inline bool isBitFieldLenEnabled() const { return m_bitFieldLenEnabled && (isBit() || isBitOffsetEnabled()); }

    /// \details 
    inline void setBitFieldLenEnabled(bool enable) { m_bitFieldLenEnabled = enable; }

    /// \details 
    inline void setBitFieldLenDisabled() { setBitFieldLenEnabled(false); }

#endif // MB_ADDRESS_CLASS_BITFIELDS_ENABLE

    /// \details Assigment operator definition.
    inline Address &operator=(uint32_t v)
    {
        uint32_t number = v % 100000;
        if ((number < 1) || (number > 65536))
        {
            m_type = cTypeUnknown;
            m_offset = 0;
            return *this;
        }
        uint16_t type = static_cast<uint16_t>(v/100000);
        switch(type)
        {
        case Modbus::Memory_0x:
        case Modbus::Memory_1x:
        case Modbus::Memory_3x:
        case Modbus::Memory_4x:
            m_type = type;
            m_offset = static_cast<uint16_t>(number-1);
            break;
        default:
            m_type = cTypeUnknown;
            m_offset = 0;
            break;
        }
        return *this;
    }

    /// \details Add operator definition. Increase address offset by `c` value
    inline Address& operator+= (uint16_t c) { m_offset += c; return *this; }

    /// \brief Make modbus address from string representaion
    /// \details Accepts every form produced by `toString()`. When `MB_ADDRESS_CLASS_BITFIELDS_ENABLE`
    /// is defined the base address may be followed by a bit suffix separated by `cIEC61131Separator`:
    /// * registers (3x/4x): `<adr>.<bitOffset>` or `<adr>.<bitOffset>.<bitFieldLen>`
    ///   (e.g. `400001.3`, `%MW0.3.4`, `%MW0000h.3.4`);
    /// * coils/discrete inputs (0x/1x): `<adr>.<bitFieldLen>` (e.g. `000001.8`, `%Q0.8`).
    /// Returns invalid `Address` if the string cannot be parsed.
    template<class StringT>
    static Address fromString(const StringT &s)
    {
        using SizeT = decltype(s.size());
        // Base address ends at the first separator (start of bit suffix) or at the end of the string
        SizeT end = 0;
        while (end < s.size() && s.at(end) != cIEC61131Separator)
            ++end;

        Address adr;
        if (s.size() && s.at(0) == '%')
        {
            SizeT i;
            // Note: 3x (%IW) handled before 1x (%I)
            if (startsWith(s, sIEC61131Prefix3x)) // Check if string starts with sIEC61131Prefix3x
            {
                adr.m_type = Modbus::Memory_3x;
                i = sizeof(sIEC61131Prefix3x)-1;
            }
            else if (startsWith(s, sIEC61131Prefix4x)) // Check if string starts with sIEC61131Prefix4x
            {
                adr.m_type = Modbus::Memory_4x;
                i = sizeof(sIEC61131Prefix4x)-1;
            }
            else if (startsWith(s, sIEC61131Prefix0x)) // Check if string starts with sIEC61131Prefix0x
            {
                adr.m_type = Modbus::Memory_0x;
                i = sizeof(sIEC61131Prefix0x)-1;
            }
            else if (startsWith(s, sIEC61131Prefix1x)) // Check if string starts with sIEC61131Prefix1x
            {
                adr.m_type = Modbus::Memory_1x;
                i = sizeof(sIEC61131Prefix1x)-1;
            }
            else
                return Address();

            adr.m_offset = 0;
            // Note: hex suffix is the last char of the base address, not of the whole string
            if ((end > i) && (s.at(end-1) == cIEC61131SuffixHex))
            {
                for (; i < end-1; i++)
                {
                    adr.m_offset *= 16;
                    int d = hexDigitValue(s.at(i));
                    if (d < 0)
                        return Address();
                    adr.m_offset += static_cast<uint16_t>(d);
                }
            }
            else
            {
                for (; i < end; i++)
                {
                    adr.m_offset *= 10;
                    int d = decDigitValue(s.at(i));
                    if (d < 0)
                        return Address();
                    adr.m_offset += static_cast<uint16_t>(d);
                }
            }
        }
        else
        {
            uint32_t acc = 0;
            for (SizeT i = 0; i < end; i++)
            {
                acc *= 10;
                int d = decDigitValue(s.at(i));
                if (d < 0)
                    return Address();
                acc += static_cast<uint16_t>(d);
            }
            adr = Address(acc);
            if (!adr.isValid())
                return Address();
        }

        if (end < s.size()) // bit suffix is present
        {
#ifdef MB_ADDRESS_CLASS_BITFIELDS_ENABLE
            uint32_t v;
            if (!parseBitSuffixField(s, end, v))
                return Address();
            if (adr.isRegister())
            {
                // First field is bit offset, optional second field is bit field length
                if (v > cMaxBitOffset)
                    return Address();
                adr.setBitOffset(static_cast<uint16_t>(v));
                if (end < s.size())
                {
                    if (!parseBitSuffixField(s, end, v) || (v < 1) || (v > cMaxBitFieldLen))
                        return Address();
                    adr.setBitFieldLen(static_cast<uint16_t>(v));
                }
            }
            else
            {
                // Coils/discrete inputs have no bit offset: the only field is bit field length
                if ((v < 1) || (v > cMaxBitFieldLen))
                    return Address();
                adr.setBitFieldLen(static_cast<uint16_t>(v));
            }
            if (end < s.size()) // too many fields
                return Address();
#else
            return Address();
#endif // MB_ADDRESS_CLASS_BITFIELDS_ENABLE
        }
        return adr;
    }

    /// \details Returns string repr of Modbus Data Address
    /// e.g. `Address(Modbus::Memory_4x, 0)` will be converted to `QString("400001")`.
    template<class StringT>
    StringT toString(Notation notation) const
    {
        if (isValid())
        {
            StringT s;
            switch (notation)
            {
            case Notation_IEC61131:
                switch (m_type)
                {
                case Modbus::Memory_0x:
                    s = StringT(sIEC61131Prefix0x) + toDecString<StringT>(offset()); break;
                case Modbus::Memory_1x:
                    s = StringT(sIEC61131Prefix1x) + toDecString<StringT>(offset()); break;
                case Modbus::Memory_3x:
                    s = StringT(sIEC61131Prefix3x) + toDecString<StringT>(offset()); break;
                case Modbus::Memory_4x:
                    s = StringT(sIEC61131Prefix4x) + toDecString<StringT>(offset()); break;
                default:
                    return StringT();
                }
                break;
            case Notation_IEC61131Hex:
            {
                switch (m_type)
                {
                case Modbus::Memory_0x:
                    s = StringT(sIEC61131Prefix0x) + toHexString<StringT>(offset()) + cIEC61131SuffixHex; break;
                case Modbus::Memory_1x:
                    s = StringT(sIEC61131Prefix1x) + toHexString<StringT>(offset()) + cIEC61131SuffixHex; break;
                case Modbus::Memory_3x:
                    s = StringT(sIEC61131Prefix3x) + toHexString<StringT>(offset()) + cIEC61131SuffixHex; break;
                case Modbus::Memory_4x:
                    s = StringT(sIEC61131Prefix4x) + toHexString<StringT>(offset()) + cIEC61131SuffixHex; break;
                default:
                    return StringT();
                }
            }
                break;
            default:
                s = toDecString<StringT>(toInt(), 6); break;
            }
#ifdef MB_ADDRESS_CLASS_BITFIELDS_ENABLE
            if (isBitOffsetEnabled())
                s = s + cIEC61131Separator + toDecString<StringT>(bitOffset());
            if (isBitFieldLenEnabled())
                s = s + cIEC61131Separator + toDecString<StringT>(bitFieldLen());
#endif // MB_ADDRESS_CLASS_BITFIELDS_ENABLE
            return s;
        }
        else
            return StringT();
    }

#ifdef MB_ADDRESS_CLASS_BITFIELDS_ENABLE
private:
    /// \brief Max value of bit offset (limited by `m_bitOffset` bit-field width)
    static constexpr uint32_t cMaxBitOffset   = 15;
    /// \brief Max value of bit field length (limited by `m_bitFieldLen` bit-field width)
    static constexpr uint32_t cMaxBitFieldLen = 31;

    /// \details Parses one decimal field of the bit suffix. `i` must point to the separator
    /// preceding the field; on return it points to the next separator or to the end of string.
    /// Returns `false` if the field is empty, contains a non-digit or is out of range.
    template<class StringT, class SizeT>
    static bool parseBitSuffixField(const StringT &s, SizeT &i, uint32_t &value)
    {
        ++i; // skip separator
        const SizeT begin = i;
        value = 0;
        for (; i < s.size() && s.at(i) != cIEC61131Separator; i++)
        {
            int d = decDigitValue(s.at(i));
            if (d < 0)
                return false;
            value = value * 10 + static_cast<uint32_t>(d);
            if (value > 0xFFFF)
                return false;
        }
        return i > begin;
    }
#endif // MB_ADDRESS_CLASS_BITFIELDS_ENABLE

private:
#ifdef MB_ADDRESS_CLASS_BITFIELDS_ENABLE
    /// \brief Internal value of `m_type` for invalid address
    /// (`Modbus::Memory_Unknown` = 0xFFFF does not fit into 5-bit `m_type`)
    static constexpr uint16_t cTypeUnknown = 0x1F;
#else  // MB_ADDRESS_CLASS_BITFIELDS_ENABLE
    static constexpr uint16_t cTypeUnknown = Modbus::Memory_Unknown;
#endif // MB_ADDRESS_CLASS_BITFIELDS_ENABLE

private:
#ifdef MB_ADDRESS_CLASS_BITFIELDS_ENABLE
    uint16_t m_type              : 5;
    uint16_t m_bitOffset         : 4;
    uint16_t m_bitOffsetEnabled  : 1;
    uint16_t m_bitFieldLen       : 4;
    uint16_t m_bitFieldLenEnabled: 1;
#else  // MB_ADDRESS_CLASS_BITFIELDS_ENABLE
    uint16_t m_type;
#endif // MB_ADDRESS_CLASS_BITFIELDS_ENABLE
    uint16_t m_offset;
};

#endif // MB_ADDRESS_CLASS_DISABLE

} //namespace Modbus

#endif // MODBUS_H
