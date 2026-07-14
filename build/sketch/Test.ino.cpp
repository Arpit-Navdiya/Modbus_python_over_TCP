#line 1 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
#include <Arduino.h>
#include <Wire.h>
#include "RTClib.h"

#include "FS.h"
#include "SPIFFS.h"
#include "SPI.h"

/*
   All-in-one hardware diagnostic sketch

   Tests included:
   - DS1307 RTC over I2C
   - PSRAM
   - Internal SPIFFS
   - External Winbond SPI flash JEDEC ID
   - RS485 Modbus RTU link
   - RS232 Modbus RTU link
   - FR/meter Modbus RTU read
   - GPRS/LTE AT connectivity

   Serial Monitor commands:
   a = run full automatic factory sequence
   1 = RTC
   2 = RS485 Modbus
   3 = RS232 Modbus
   4 = GPRS/LTE
   5 = FR/meter Modbus
   6 = Winbond SPI flash
   7 = SPIFFS
   8 = PSRAM
   b = bridge USB Serial to GPRS modem, ESC exits bridge
   ? = print menu
*/

// ---------------------------------------------------------------------------
// Board pin map
// ---------------------------------------------------------------------------
#define SWITCH_PIN 38
#define MUX_A0 36
#define MUX_A1 37

#define FR_RX 15
#define FR_TX 14

#define GPRS_RX 1
#define GPRS_TX 2

// Set these if your RTC is not on the default ESP32 I2C pins.
#define I2C_SDA_PIN -1
#define I2C_SCL_PIN -1

// Set this if your RS485 transceiver needs manual TX enable.
// Leave -1 for auto-direction boards.
#define RS485_DE_RE_PIN -1

// External Winbond/W25Q flash. Change CS/pins to match your custom board.
// If your board does not expose a separate Winbond chip, set WINBOND_CS_PIN -1.
#define WINBOND_CS_PIN 5
#define WINBOND_SCK_PIN -1
#define WINBOND_MISO_PIN -1
#define WINBOND_MOSI_PIN -1
#define WINBOND_SPI_HZ 1000000UL

// ---------------------------------------------------------------------------
// Test configuration
// ---------------------------------------------------------------------------
#define USB_BAUD 115200

// Modbus settings used by Modbus Slave / meter / inverter simulator.
#define MODBUS_BAUD 9600
#define MODBUS_SERIAL_CONFIG SERIAL_8N1
#define MODBUS_TIMEOUT_MS 1200
#define MODBUS_INTERFRAME_GAP_MS 40
#define MODBUS_FUNCTION_READ_HOLDING 0x03

// Generic PC Modbus Slave test values for RS485 and RS232.
// Match these with Modbus Slave on the PC.
#define MODBUS_TEST_SLAVE_ID 1
#define MODBUS_TEST_REGISTER 0
#define MODBUS_TEST_COUNT 2

// FR/meter check. Use this for the real meter side of the board.
#define FR_CHECK_USES_RS485 1
#define FR_SLAVE_ID 1
#define FR_START_REGISTER 0
#define FR_REGISTER_COUNT 2

// GPRS/LTE modem. If your modem UART is fixed to 1000000, change this.
// The sketch also tries common baud rates if this one does not answer.
#define GPRS_BAUD_PRIMARY 115200
#define GPRS_BAUD_FAST 1000000UL
#define GPRS_AT_TIMEOUT_MS 1500
#define GPRS_SET_BAUD_TIMEOUT_MS 2500

#define UPDATE_URL "http://192.168.4.2"

#define SWITCH_BOOT_DELAY_MS 5000UL
#define TEST_STEP_DELAY_MS 2000UL
#define SWITCH_PROMPT_REPEAT_MS 2000UL

// Keep false unless you intentionally want SPIFFS formatted if mount fails.
#define SPIFFS_FORMAT_ON_FAIL false

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------
RTC_DS1307 ds1307rtc;

uint32_t detectedGprsBaud = 0;
bool gprsBridgeMode = false;
bool factorySequenceRunning = false;
bool factorySequenceComplete = false;

enum TestStatus : uint8_t
{
    STATUS_PASS,
    STATUS_WARN,
    STATUS_FAIL,
    STATUS_SKIP
};

struct TestResult
{
    const char *name;
    TestStatus status;
    String detail;
};

static const uint8_t MAX_RESULTS = 10;
TestResult results[MAX_RESULTS];
uint8_t resultCount = 0;

enum FrBusMode : uint8_t
{
    BUS_RS485,
    BUS_RS232
};

// ---------------------------------------------------------------------------
// Small helpers
// ---------------------------------------------------------------------------
#line 143 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
TestResult makeResult(const char *name, TestStatus status, const String &detail);
#line 152 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
const char * statusText(TestStatus status);
#line 164 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
const char * busName(FrBusMode bus);
#line 169 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void printLine();
#line 174 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void printResult(const TestResult &result);
#line 179 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void clearResults();
#line 184 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void recordResult(const TestResult &result);
#line 193 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void recordFactoryResult(const TestResult &result, bool requiredForUpdate, bool &allRequiredChecksPassed);
#line 206 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void printSummary();
#line 230 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
String hexDump(const uint8_t *data, size_t len);
#line 246 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
String formatDateTime(const DateTime &dt);
#line 254 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void drainSerial(HardwareSerial &port);
#line 265 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void beginI2C();
#line 274 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
uint8_t scanI2C(bool verbose);
#line 304 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
TestResult runRTCCheck();
#line 337 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
TestResult runPsramCheck();
#line 373 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
TestResult runSPIFFSCheck();
#line 421 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void beginWinbondSPI();
#line 435 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void winbondSelect();
#line 442 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void winbondDeselect();
#line 449 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
TestResult runWinbondCheck();
#line 504 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void setupMux(FrBusMode bus);
#line 519 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void beginFrSerial();
#line 527 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void setRS485Transmit(bool enabled);
#line 537 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
uint16_t modbusCRC16(const uint8_t *data, size_t len);
#line 559 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
size_t readSerialFrame(HardwareSerial &port, uint8_t *buffer, size_t maxLen, uint32_t timeoutMs, uint32_t frameGapMs);
#line 591 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
bool crcMatches(const uint8_t *frame, size_t len);
#line 603 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
TestResult evaluateModbusResponse(const char *testName, FrBusMode bus, uint8_t slaveId, uint16_t startRegister, uint16_t count, const uint8_t *raw, size_t rawLen);
#line 687 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
TestResult modbusReadHolding(const char *testName, FrBusMode bus, uint8_t slaveId, uint16_t startRegister, uint16_t count);
#line 738 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
TestResult runRS485Check();
#line 744 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
TestResult runRS232Check();
#line 750 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
TestResult runFRCheck();
#line 761 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
TestResult runFRCheckOnBus(FrBusMode bus);
#line 770 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
String readGprsResponse(uint32_t timeoutMs);
#line 798 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
String sendAT(const char *command, uint32_t timeoutMs);
#line 806 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
String sendATWithStepDelay(const char *command, uint32_t timeoutMs);
#line 813 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
bool responseOK(const String &response);
#line 818 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
bool responseRegistered(const String &response);
#line 823 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
int parseCSQ(const String &response);
#line 851 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
String extractLongDigitRun(const String &response, uint8_t minLen);
#line 874 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
String extractGprsClock(const String &response);
#line 900 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
String csqQualityText(int csqValue);
#line 925 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
String formatCSQ(int csqValue);
#line 944 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
bool detectGprsBaud();
#line 997 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
TestResult runGPRSStatusAtOpenBaud(const char *testName, uint32_t baud);
#line 1053 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
TestResult runGPRSFixedBaudCheck(const char *testName, uint32_t baud, bool required);
#line 1076 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
TestResult runGPRSCheck();
#line 1117 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
TestResult runGPRSFactoryCheck();
#line 1271 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void printMenu();
#line 1289 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void startGprsBridge();
#line 1313 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void serviceGprsBridge();
#line 1335 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
bool switchIsOff(uint8_t switchState);
#line 1340 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void printSwitchStateHeader(uint8_t switchState);
#line 1359 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void openGprsSerialOnly(uint32_t baud);
#line 1368 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void configureSwitchProfile(FrBusMode bus);
#line 1376 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void waitForSwitchBootSettle();
#line 1383 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void waitBetweenDiagnosticSteps();
#line 1390 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void waitForSwitchState(bool wantOff);
#line 1416 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void printUpdateGate(bool allowed);
#line 1437 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void runAutomatedFactorySequence();
#line 1520 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void runOneFromCommand(char command);
#line 1583 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void setup();
#line 1611 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
void loop();
#line 143 "C:\\Users\\Admin\\OneDrive\\Desktop\\Test\\Test.ino"
TestResult makeResult(const char *name, TestStatus status, const String &detail)
{
    TestResult result;
    result.name = name;
    result.status = status;
    result.detail = detail;
    return result;
}

const char *statusText(TestStatus status)
{
    switch (status)
    {
        case STATUS_PASS: return "PASS";
        case STATUS_WARN: return "WARN";
        case STATUS_FAIL: return "FAIL";
        case STATUS_SKIP: return "SKIP";
        default: return "----";
    }
}

const char *busName(FrBusMode bus)
{
    return bus == BUS_RS485 ? "RS485" : "RS232";
}

void printLine()
{
    Serial.println("------------------------------------------------------------");
}

void printResult(const TestResult &result)
{
    Serial.printf("[%s] %-10s %s\n", statusText(result.status), result.name, result.detail.c_str());
}

void clearResults()
{
    resultCount = 0;
}

void recordResult(const TestResult &result)
{
    if (resultCount < MAX_RESULTS)
    {
        results[resultCount++] = result;
    }
    printResult(result);
}

void recordFactoryResult(const TestResult &result, bool requiredForUpdate,
                         bool &allRequiredChecksPassed)
{
    recordResult(result);

    if (requiredForUpdate && result.status != STATUS_PASS)
    {
        allRequiredChecksPassed = false;
        Serial.print("Required check failed for update gate: ");
        Serial.println(result.name);
    }
}

void printSummary()
{
    uint8_t passCount = 0;
    uint8_t warnCount = 0;
    uint8_t failCount = 0;
    uint8_t skipCount = 0;

    for (uint8_t i = 0; i < resultCount; i++)
    {
        switch (results[i].status)
        {
            case STATUS_PASS: passCount++; break;
            case STATUS_WARN: warnCount++; break;
            case STATUS_FAIL: failCount++; break;
            case STATUS_SKIP: skipCount++; break;
        }
    }

    printLine();
    Serial.printf("SUMMARY: PASS=%u  WARN=%u  FAIL=%u  SKIP=%u\n",
                  passCount, warnCount, failCount, skipCount);
    printLine();
}

String hexDump(const uint8_t *data, size_t len)
{
    String out;
    char item[4];
    for (size_t i = 0; i < len; i++)
    {
        if (i > 0)
        {
            out += ' ';
        }
        snprintf(item, sizeof(item), "%02X", data[i]);
        out += item;
    }
    return out;
}

String formatDateTime(const DateTime &dt)
{
    char buffer[24];
    snprintf(buffer, sizeof(buffer), "%04u-%02u-%02u %02u:%02u:%02u",
             dt.year(), dt.month(), dt.day(), dt.hour(), dt.minute(), dt.second());
    return String(buffer);
}

void drainSerial(HardwareSerial &port)
{
    while (port.available())
    {
        port.read();
    }
}

// ---------------------------------------------------------------------------
// I2C / RTC
// ---------------------------------------------------------------------------
void beginI2C()
{
#if I2C_SDA_PIN >= 0 && I2C_SCL_PIN >= 0
    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
#else
    Wire.begin();
#endif
}

uint8_t scanI2C(bool verbose)
{
    uint8_t count = 0;

    if (verbose)
    {
        Serial.println("Scanning I2C bus...");
    }

    for (uint8_t address = 1; address < 127; address++)
    {
        Wire.beginTransmission(address);
        if (Wire.endTransmission() == 0)
        {
            count++;
            if (verbose)
            {
                Serial.printf("  I2C device found at 0x%02X\n", address);
            }
        }
    }

    if (verbose && count == 0)
    {
        Serial.println("  No I2C devices found");
    }

    return count;
}

TestResult runRTCCheck()
{
    Serial.println();
    Serial.println("RTC CHECK");

    uint8_t deviceCount = scanI2C(true);

    if (!ds1307rtc.begin())
    {
        String detail = "DS1307 not detected. I2C devices found=";
        detail += deviceCount;
        return makeResult("RTC", STATUS_FAIL, detail);
    }

    if (!ds1307rtc.isrunning())
    {
        ds1307rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
        DateTime now = ds1307rtc.now();
        return makeResult("RTC", STATUS_WARN,
                          "DS1307 was stopped, adjusted to compile time: " + formatDateTime(now));
    }

    DateTime now = ds1307rtc.now();
    String detail = "DS1307 running, time=";
    detail += formatDateTime(now);
    detail += ", unix=";
    detail += now.unixtime();
    return makeResult("RTC", STATUS_PASS, detail);
}

// ---------------------------------------------------------------------------
// PSRAM / internal SPIFFS
// ---------------------------------------------------------------------------
TestResult runPsramCheck()
{
    Serial.println();
    Serial.println("PSRAM CHECK");

    if (!psramInit())
    {
        return makeResult("PSRAM", STATUS_WARN, "PSRAM not available or not enabled for this board");
    }

    uint8_t *probe = (uint8_t *)ps_malloc(256);
    if (probe == nullptr)
    {
        return makeResult("PSRAM", STATUS_FAIL, "ps_malloc failed");
    }

    for (uint16_t i = 0; i < 256; i++)
    {
        probe[i] = (uint8_t)i;
    }

    bool ok = true;
    for (uint16_t i = 0; i < 256; i++)
    {
        if (probe[i] != (uint8_t)i)
        {
            ok = false;
            break;
        }
    }
    free(probe);

    return makeResult("PSRAM", ok ? STATUS_PASS : STATUS_FAIL,
                      ok ? "allocation/write/read OK" : "memory verification failed");
}

TestResult runSPIFFSCheck()
{
    Serial.println();
    Serial.println("SPIFFS CHECK");

    if (!SPIFFS.begin(SPIFFS_FORMAT_ON_FAIL))
    {
        return makeResult("SPIFFS", STATUS_FAIL, "mount failed");
    }

    const char *path = "/diag.txt";
    uint32_t token = millis();

    File writer = SPIFFS.open(path, FILE_WRITE);
    if (!writer)
    {
        return makeResult("SPIFFS", STATUS_FAIL, "could not open /diag.txt for write");
    }
    writer.printf("diag-token=%lu\n", (unsigned long)token);
    writer.close();

    File reader = SPIFFS.open(path, FILE_READ);
    if (!reader)
    {
        return makeResult("SPIFFS", STATUS_FAIL, "could not open /diag.txt for read");
    }
    String content = reader.readString();
    reader.close();

    if (content.indexOf(String(token)) < 0)
    {
        return makeResult("SPIFFS", STATUS_FAIL, "readback content did not match written token");
    }

    String detail = "read/write OK";
#if defined(ESP32)
    detail += ", used=";
    detail += SPIFFS.usedBytes();
    detail += "/";
    detail += SPIFFS.totalBytes();
    detail += " bytes";
#endif
    return makeResult("SPIFFS", STATUS_PASS, detail);
}

// ---------------------------------------------------------------------------
// External Winbond SPI flash
// ---------------------------------------------------------------------------
void beginWinbondSPI()
{
#if WINBOND_CS_PIN >= 0
    pinMode(WINBOND_CS_PIN, OUTPUT);
    digitalWrite(WINBOND_CS_PIN, HIGH);

#if WINBOND_SCK_PIN >= 0 && WINBOND_MISO_PIN >= 0 && WINBOND_MOSI_PIN >= 0
    SPI.begin(WINBOND_SCK_PIN, WINBOND_MISO_PIN, WINBOND_MOSI_PIN, WINBOND_CS_PIN);
#else
    SPI.begin();
#endif
#endif
}

void winbondSelect()
{
#if WINBOND_CS_PIN >= 0
    digitalWrite(WINBOND_CS_PIN, LOW);
#endif
}

void winbondDeselect()
{
#if WINBOND_CS_PIN >= 0
    digitalWrite(WINBOND_CS_PIN, HIGH);
#endif
}

TestResult runWinbondCheck()
{
    Serial.println();
    Serial.println("WINBOND CHECK");

#if WINBOND_CS_PIN < 0
    return makeResult("WINBOND", STATUS_SKIP, "WINBOND_CS_PIN is disabled");
#else
    beginWinbondSPI();

    uint8_t id[3] = {0, 0, 0};

    SPI.beginTransaction(SPISettings(WINBOND_SPI_HZ, MSBFIRST, SPI_MODE0));
    winbondSelect();
    SPI.transfer(0x9F); // JEDEC ID
    id[0] = SPI.transfer(0x00);
    id[1] = SPI.transfer(0x00);
    id[2] = SPI.transfer(0x00);
    winbondDeselect();
    SPI.endTransaction();

    bool blank = (id[0] == 0x00 && id[1] == 0x00 && id[2] == 0x00) ||
                 (id[0] == 0xFF && id[1] == 0xFF && id[2] == 0xFF);

    String detail = "JEDEC ID=";
    detail += hexDump(id, sizeof(id));

    if (blank)
    {
        detail += ". Check CS/SCK/MISO/MOSI pins and flash power";
        return makeResult("WINBOND", STATUS_FAIL, detail);
    }

    if (id[2] >= 0x10 && id[2] <= 0x1F)
    {
        uint32_t bytes = 1UL << id[2];
        detail += ", approx capacity=";
        detail += bytes / (1024UL * 1024UL);
        detail += " MB";
    }

    if (id[0] == 0xEF)
    {
        detail += ", manufacturer=Winbond";
        return makeResult("WINBOND", STATUS_PASS, detail);
    }

    detail += ", manufacturer is not Winbond";
    return makeResult("WINBOND", STATUS_WARN, detail);
#endif
}

// ---------------------------------------------------------------------------
// Modbus RTU over RS485 / RS232 / FR
// ---------------------------------------------------------------------------
void setupMux(FrBusMode bus)
{
    if (bus == BUS_RS485)
    {
        digitalWrite(MUX_A0, LOW);
        digitalWrite(MUX_A1, LOW);
    }
    else
    {
        digitalWrite(MUX_A0, HIGH);
        digitalWrite(MUX_A1, LOW);
    }
    delay(80);
}

void beginFrSerial()
{
    Serial2.end();
    delay(20);
    Serial2.begin(MODBUS_BAUD, MODBUS_SERIAL_CONFIG, FR_RX, FR_TX);
    drainSerial(Serial2);
}

void setRS485Transmit(bool enabled)
{
#if RS485_DE_RE_PIN >= 0
    digitalWrite(RS485_DE_RE_PIN, enabled ? HIGH : LOW);
    delayMicroseconds(80);
#else
    (void)enabled;
#endif
}

uint16_t modbusCRC16(const uint8_t *data, size_t len)
{
    uint16_t crc = 0xFFFF;
    for (size_t pos = 0; pos < len; pos++)
    {
        crc ^= data[pos];
        for (uint8_t i = 0; i < 8; i++)
        {
            if (crc & 0x0001)
            {
                crc >>= 1;
                crc ^= 0xA001;
            }
            else
            {
                crc >>= 1;
            }
        }
    }
    return crc;
}

size_t readSerialFrame(HardwareSerial &port, uint8_t *buffer, size_t maxLen,
                       uint32_t timeoutMs, uint32_t frameGapMs)
{
    size_t len = 0;
    bool seenByte = false;
    uint32_t startMs = millis();
    uint32_t lastByteMs = startMs;

    while ((millis() - startMs) < timeoutMs)
    {
        while (port.available())
        {
            int value = port.read();
            if (value >= 0 && len < maxLen)
            {
                buffer[len++] = (uint8_t)value;
                seenByte = true;
                lastByteMs = millis();
            }
        }

        if (seenByte && (millis() - lastByteMs) >= frameGapMs)
        {
            break;
        }

        delay(1);
    }

    return len;
}

bool crcMatches(const uint8_t *frame, size_t len)
{
    if (len < 4)
    {
        return false;
    }

    uint16_t received = frame[len - 2] | ((uint16_t)frame[len - 1] << 8);
    uint16_t calculated = modbusCRC16(frame, len - 2);
    return received == calculated;
}

TestResult evaluateModbusResponse(const char *testName, FrBusMode bus,
                                  uint8_t slaveId, uint16_t startRegister,
                                  uint16_t count, const uint8_t *raw,
                                  size_t rawLen)
{
    if (rawLen == 0)
    {
        String detail = String(busName(bus)) + " no response. Check wiring, baud, parity, slave ID, and Modbus Slave app";
        return makeResult(testName, STATUS_FAIL, detail);
    }

    Serial.print("Raw response: ");
    Serial.println(hexDump(raw, rawLen));

    for (size_t offset = 0; offset + 5 <= rawLen; offset++)
    {
        if (raw[offset] != slaveId)
        {
            continue;
        }

        uint8_t functionCode = raw[offset + 1];

        if (functionCode == (MODBUS_FUNCTION_READ_HOLDING | 0x80))
        {
            const size_t frameLen = 5;
            if (offset + frameLen <= rawLen && crcMatches(raw + offset, frameLen))
            {
                String detail = String(busName(bus)) + " Modbus exception code=";
                detail += raw[offset + 2];
                return makeResult(testName, STATUS_FAIL, detail);
            }
            continue;
        }

        if (functionCode != MODBUS_FUNCTION_READ_HOLDING)
        {
            continue;
        }

        uint8_t byteCount = raw[offset + 2];
        size_t frameLen = 5 + byteCount;
        if (offset + frameLen > rawLen)
        {
            continue;
        }

        if (!crcMatches(raw + offset, frameLen))
        {
            continue;
        }

        String detail = String(busName(bus)) + " slave=";
        detail += slaveId;
        detail += ", ";

        uint16_t registerValues = byteCount / 2;
        if (registerValues < count)
        {
            detail += "short data, ";
        }

        for (uint16_t i = 0; i < registerValues; i++)
        {
            if (i > 0)
            {
                detail += ", ";
            }
            uint16_t valueOffset = offset + 3 + (i * 2);
            uint16_t value = ((uint16_t)raw[valueOffset] << 8) | raw[valueOffset + 1];
            detail += "R";
            detail += startRegister + i;
            detail += "=";
            detail += value;
        }

        return makeResult(testName, STATUS_PASS, detail);
    }

    String detail = String(busName(bus)) + " invalid Modbus response: ";
    detail += hexDump(raw, rawLen);
    return makeResult(testName, STATUS_FAIL, detail);
}

TestResult modbusReadHolding(const char *testName, FrBusMode bus,
                             uint8_t slaveId, uint16_t startRegister,
                             uint16_t count)
{
    Serial.println();
    Serial.print(testName);
    Serial.println(" CHECK");

    setupMux(bus);
    beginFrSerial();

    uint8_t request[8];
    request[0] = slaveId;
    request[1] = MODBUS_FUNCTION_READ_HOLDING;
    request[2] = highByte(startRegister);
    request[3] = lowByte(startRegister);
    request[4] = highByte(count);
    request[5] = lowByte(count);

    uint16_t crc = modbusCRC16(request, 6);
    request[6] = lowByte(crc);
    request[7] = highByte(crc);

    Serial.printf("%s mux selected, baud=%lu, slave=%u, register=%u, count=%u\n",
                  busName(bus), (unsigned long)MODBUS_BAUD, slaveId, startRegister, count);
    Serial.print("Request: ");
    Serial.println(hexDump(request, sizeof(request)));

    drainSerial(Serial2);

    if (bus == BUS_RS485)
    {
        setRS485Transmit(true);
    }

    Serial2.write(request, sizeof(request));
    Serial2.flush();

    if (bus == BUS_RS485)
    {
        setRS485Transmit(false);
    }

    uint8_t response[128];
    size_t responseLen = readSerialFrame(Serial2, response, sizeof(response),
                                         MODBUS_TIMEOUT_MS, MODBUS_INTERFRAME_GAP_MS);

    return evaluateModbusResponse(testName, bus, slaveId, startRegister, count,
                                  response, responseLen);
}

TestResult runRS485Check()
{
    return modbusReadHolding("RS485", BUS_RS485, MODBUS_TEST_SLAVE_ID,
                             MODBUS_TEST_REGISTER, MODBUS_TEST_COUNT);
}

TestResult runRS232Check()
{
    return modbusReadHolding("RS232", BUS_RS232, MODBUS_TEST_SLAVE_ID,
                             MODBUS_TEST_REGISTER, MODBUS_TEST_COUNT);
}

TestResult runFRCheck()
{
#if FR_CHECK_USES_RS485
    return modbusReadHolding("FR", BUS_RS485, FR_SLAVE_ID,
                             FR_START_REGISTER, FR_REGISTER_COUNT);
#else
    return modbusReadHolding("FR", BUS_RS232, FR_SLAVE_ID,
                             FR_START_REGISTER, FR_REGISTER_COUNT);
#endif
}

TestResult runFRCheckOnBus(FrBusMode bus)
{
    return modbusReadHolding("FR", bus, FR_SLAVE_ID,
                             FR_START_REGISTER, FR_REGISTER_COUNT);
}

// ---------------------------------------------------------------------------
// GPRS/LTE AT diagnostics
// ---------------------------------------------------------------------------
String readGprsResponse(uint32_t timeoutMs)
{
    String response;
    uint32_t startMs = millis();
    uint32_t lastByteMs = startMs;
    bool seenByte = false;

    while ((millis() - startMs) < timeoutMs)
    {
        while (Serial1.available())
        {
            response += (char)Serial1.read();
            seenByte = true;
            lastByteMs = millis();
        }

        if (seenByte && (millis() - lastByteMs) > 120)
        {
            break;
        }

        delay(1);
    }

    response.trim();
    return response;
}

String sendAT(const char *command, uint32_t timeoutMs)
{
    drainSerial(Serial1);
    Serial1.print(command);
    Serial1.print("\r\n");
    return readGprsResponse(timeoutMs);
}

String sendATWithStepDelay(const char *command, uint32_t timeoutMs)
{
    String response = sendAT(command, timeoutMs);
    delay(TEST_STEP_DELAY_MS);
    return response;
}

bool responseOK(const String &response)
{
    return response.indexOf("OK") >= 0;
}

bool responseRegistered(const String &response)
{
    return response.indexOf(",1") >= 0 || response.indexOf(",5") >= 0;
}

int parseCSQ(const String &response)
{
    int start = response.indexOf("+CSQ:");
    if (start < 0)
    {
        return -1;
    }

    int pos = start + 5;
    while (pos < response.length() && (response[pos] < '0' || response[pos] > '9'))
    {
        pos++;
    }

    int end = pos;
    while (end < response.length() && response[end] >= '0' && response[end] <= '9')
    {
        end++;
    }

    if (end == pos)
    {
        return -1;
    }

    return response.substring(pos, end).toInt();
}

String extractLongDigitRun(const String &response, uint8_t minLen)
{
    String current;

    for (uint16_t i = 0; i < response.length(); i++)
    {
        char c = response[i];
        if (c >= '0' && c <= '9')
        {
            current += c;
            continue;
        }

        if (current.length() >= minLen)
        {
            return current;
        }
        current = "";
    }

    return current.length() >= minLen ? current : "";
}

String extractGprsClock(const String &response)
{
    int start = response.indexOf("+CCLK:");
    if (start < 0)
    {
        return "";
    }

    int firstQuote = response.indexOf('"', start);
    int secondQuote = firstQuote >= 0 ? response.indexOf('"', firstQuote + 1) : -1;
    if (firstQuote >= 0 && secondQuote > firstQuote)
    {
        return response.substring(firstQuote + 1, secondQuote);
    }

    int lineEnd = response.indexOf('\n', start);
    if (lineEnd < 0)
    {
        lineEnd = response.length();
    }

    String value = response.substring(start + 6, lineEnd);
    value.trim();
    return value;
}

String csqQualityText(int csqValue)
{
    if (csqValue < 0 || csqValue == 99)
    {
        return "UNKNOWN";
    }

    if (csqValue < 10)
    {
        return "LOW";
    }

    if (csqValue < 15)
    {
        return "OK";
    }

    if (csqValue < 20)
    {
        return "GOOD";
    }

    return "STRONG";
}

String formatCSQ(int csqValue)
{
    if (csqValue < 0 || csqValue == 99)
    {
        return "UNKNOWN";
    }

    int dbm = -113 + (2 * csqValue);
    String detail = String(csqValue);
    detail += " (";
    detail += dbm;
    detail += " dBm, ";
    detail += csqQualityText(csqValue);
    detail += ")";
    return detail;
}

bool openGprsAtBaud(uint32_t baud);

bool detectGprsBaud()
{
    const uint32_t baudList[] = {GPRS_BAUD_PRIMARY, GPRS_BAUD_FAST, 115200UL, 9600UL, 57600UL};

    for (uint8_t i = 0; i < (sizeof(baudList) / sizeof(baudList[0])); i++)
    {
        bool duplicate = false;
        for (uint8_t j = 0; j < i; j++)
        {
            if (baudList[j] == baudList[i])
            {
                duplicate = true;
                break;
            }
        }

        if (duplicate)
        {
            continue;
        }

        Serial.printf("Trying modem baud %lu...\n", (unsigned long)baudList[i]);
        if (openGprsAtBaud(baudList[i]))
        {
            return true;
        }
    }

    return false;
}

bool openGprsAtBaud(uint32_t baud)
{
    Serial1.end();
    delay(80);
    Serial1.begin(baud, SERIAL_8N1, GPRS_RX, GPRS_TX);
    delay(300);
    drainSerial(Serial1);

    for (uint8_t attempt = 0; attempt < 3; attempt++)
    {
        String response = sendAT("AT", 900);
        if (responseOK(response))
        {
            detectedGprsBaud = baud;
            return true;
        }
        delay(200);
    }

    return false;
}

TestResult runGPRSStatusAtOpenBaud(const char *testName, uint32_t baud)
{
    String ate = sendATWithStepDelay("ATE0", 1000);
    (void)ate;

    String ati = sendATWithStepDelay("ATI", 1500);
    String sim = sendATWithStepDelay("AT+CPIN?", GPRS_AT_TIMEOUT_MS);
    String csq = sendATWithStepDelay("AT+CSQ", GPRS_AT_TIMEOUT_MS);
    String creg = sendATWithStepDelay("AT+CREG?", GPRS_AT_TIMEOUT_MS);
    String cgreg = sendATWithStepDelay("AT+CGREG?", GPRS_AT_TIMEOUT_MS);
    String cereg = sendATWithStepDelay("AT+CEREG?", GPRS_AT_TIMEOUT_MS);
    String cgatt = sendATWithStepDelay("AT+CGATT?", GPRS_AT_TIMEOUT_MS);

    Serial.println("ATI:");
    Serial.println(ati);
    Serial.println("CPIN:");
    Serial.println(sim);
    Serial.println("CSQ:");
    Serial.println(csq);
    Serial.println("CREG/CGREG/CEREG:");
    Serial.println(creg);
    Serial.println(cgreg);
    Serial.println(cereg);
    Serial.println("CGATT:");
    Serial.println(cgatt);

    bool simReady = sim.indexOf("READY") >= 0;
    bool registered = responseRegistered(creg) || responseRegistered(cgreg) || responseRegistered(cereg);
    bool attachKnown = cgatt.indexOf("+CGATT:") >= 0;
    bool attached = cgatt.indexOf("+CGATT: 1") >= 0 || cgatt.indexOf("+CGATT:1") >= 0;
    int csqValue = parseCSQ(csq);

    String detail = "baud=";
    detail += baud;
    detail += ", SIM=";
    detail += simReady ? "READY" : "NOT_READY";
    detail += ", CSQ=";
    detail += csqValue;
    detail += ", registered=";
    detail += registered ? "YES" : "NO";
    detail += ", packet_attach=";
    detail += attachKnown ? (attached ? "YES" : "NO") : "UNKNOWN";

    if (!simReady || !registered)
    {
        return makeResult(testName, STATUS_FAIL, detail);
    }

    if ((csqValue >= 0 && csqValue < 10) || (attachKnown && !attached))
    {
        return makeResult(testName, STATUS_WARN, detail);
    }

    return makeResult(testName, STATUS_PASS, detail);
}

TestResult runGPRSFixedBaudCheck(const char *testName, uint32_t baud, bool required)
{
    Serial.println();
    Serial.print(testName);
    Serial.println(" CHECK");
    Serial.printf("Opening GPRS UART at %lu baud...\n", (unsigned long)baud);

    if (!openGprsAtBaud(baud))
    {
        String detail = "No AT response at ";
        detail += baud;
        detail += " baud";
        if (!required)
        {
            detail += "; continuing with next baud test";
        }
        return makeResult(testName, required ? STATUS_FAIL : STATUS_WARN, detail);
    }

    Serial.printf("Modem answered at %lu baud\n", (unsigned long)baud);
    return runGPRSStatusAtOpenBaud(testName, baud);
}

TestResult runGPRSCheck()
{
    Serial.println();
    Serial.println("GPRS/LTE CHECK");

    const uint32_t baudList[] = {GPRS_BAUD_PRIMARY, GPRS_BAUD_FAST, 115200UL, 9600UL, 57600UL};
    bool modemReady = false;

    for (uint8_t i = 0; i < (sizeof(baudList) / sizeof(baudList[0])); i++)
    {
        bool duplicate = false;
        for (uint8_t j = 0; j < i; j++)
        {
            if (baudList[j] == baudList[i])
            {
                duplicate = true;
            }
        }
        if (duplicate)
        {
            continue;
        }

        Serial.printf("Trying modem baud %lu...\n", (unsigned long)baudList[i]);
        if (openGprsAtBaud(baudList[i]))
        {
            modemReady = true;
            break;
        }
    }

    if (!modemReady)
    {
        return makeResult("GPRS", STATUS_FAIL,
                          "No AT response. Check RX/TX pins, modem power, ground, and UART baud");
    }

    Serial.printf("Modem answered at %lu baud\n", (unsigned long)detectedGprsBaud);
    return runGPRSStatusAtOpenBaud("GPRS", detectedGprsBaud);
}

TestResult runGPRSFactoryCheck()
{
    Serial.println();
    Serial.println("GPRS/LTE FACTORY CHECK");
    Serial.println("Checking AT, SIM, CSQ signal, modem clock, IMEI, network, and 1 Mbps baud");

    if (!detectGprsBaud())
    {
        return makeResult("GPRS", STATUS_FAIL,
                          "No AT response. Check RX/TX pins, modem power, ground, and UART baud");
    }

    uint32_t startingBaud = detectedGprsBaud;
    Serial.printf("Modem answered at %lu baud\n", (unsigned long)startingBaud);

    String ate = sendATWithStepDelay("ATE0", 1000);
    (void)ate;

    String imeiResponse = sendATWithStepDelay("AT+CGSN", GPRS_AT_TIMEOUT_MS);
    String imei = extractLongDigitRun(imeiResponse, 14);
    if (imei.length() == 0)
    {
        imeiResponse = sendATWithStepDelay("AT+GSN", GPRS_AT_TIMEOUT_MS);
        imei = extractLongDigitRun(imeiResponse, 14);
    }

    String clockResponse = sendATWithStepDelay("AT+CCLK?", GPRS_AT_TIMEOUT_MS);
    String modemClock = extractGprsClock(clockResponse);

    String sim = sendATWithStepDelay("AT+CPIN?", GPRS_AT_TIMEOUT_MS);
    String csq = sendATWithStepDelay("AT+CSQ", GPRS_AT_TIMEOUT_MS);
    String creg = sendATWithStepDelay("AT+CREG?", GPRS_AT_TIMEOUT_MS);
    String cgreg = sendATWithStepDelay("AT+CGREG?", GPRS_AT_TIMEOUT_MS);
    String cereg = sendATWithStepDelay("AT+CEREG?", GPRS_AT_TIMEOUT_MS);
    String cgatt = sendATWithStepDelay("AT+CGATT?", GPRS_AT_TIMEOUT_MS);

    int csqValue = parseCSQ(csq);
    bool signalKnown = csqValue >= 0 && csqValue != 99;
    bool lowSignal = signalKnown && csqValue < 10;
    bool simReady = sim.indexOf("READY") >= 0;
    bool registered = responseRegistered(creg) || responseRegistered(cgreg) || responseRegistered(cereg);
    bool attachKnown = cgatt.indexOf("+CGATT:") >= 0;
    bool attached = cgatt.indexOf("+CGATT: 1") >= 0 || cgatt.indexOf("+CGATT:1") >= 0;
    bool imeiOk = imei.length() >= 14;
    bool clockOk = modemClock.length() > 0;

    Serial.print("IMEI: ");
    if (imeiOk)
    {
        Serial.println(imei);
    }
    else
    {
        Serial.println("NOT FOUND");
    }
    Serial.print("GPRS CLOCK: ");
    if (clockOk)
    {
        Serial.println(modemClock);
    }
    else
    {
        Serial.println("NOT FOUND");
    }
    Serial.print("CSQ SIGNAL: ");
    Serial.println(formatCSQ(csqValue));
    Serial.println("CPIN:");
    Serial.println(sim);
    Serial.println("CREG/CGREG/CEREG:");
    Serial.println(creg);
    Serial.println(cgreg);
    Serial.println(cereg);
    Serial.println("CGATT:");
    Serial.println(cgatt);

    String setBaudResponse;
    if (startingBaud != GPRS_BAUD_FAST)
    {
        Serial.printf("Setting modem baud to %lu...\n", (unsigned long)GPRS_BAUD_FAST);
        setBaudResponse = sendAT("AT+IPR=1000000", GPRS_SET_BAUD_TIMEOUT_MS);
        delay(700);
    }
    else
    {
        setBaudResponse = "Already at 1000000";
    }

    bool fastBaudVerified = openGprsAtBaud(GPRS_BAUD_FAST);
    String storeResponse;
    if (fastBaudVerified)
    {
        storeResponse = sendAT("AT&W", GPRS_AT_TIMEOUT_MS);
    }

    Serial.println("BAUD SET RESPONSE:");
    Serial.println(setBaudResponse);
    Serial.print("1 MBPS VERIFY: ");
    Serial.println(fastBaudVerified ? "OK" : "FAILED");
    Serial.println("BAUD SAVE RESPONSE:");
    if (storeResponse.length() > 0)
    {
        Serial.println(storeResponse);
    }
    else
    {
        Serial.println("NOT SAVED/NO RESPONSE");
    }

    String detail = "IMEI=";
    if (imeiOk)
    {
        detail += imei;
    }
    else
    {
        detail += "NOT_FOUND";
    }
    detail += ", clock=";
    if (clockOk)
    {
        detail += modemClock;
    }
    else
    {
        detail += "NOT_FOUND";
    }
    detail += ", CSQ=";
    detail += formatCSQ(csqValue);
    detail += ", SIM=";
    detail += simReady ? "READY" : "NOT_READY";
    detail += ", registered=";
    detail += registered ? "YES" : "NO";
    detail += ", packet_attach=";
    detail += attachKnown ? (attached ? "YES" : "NO") : "UNKNOWN";
    detail += ", baud_1mbps=";
    detail += fastBaudVerified ? "OK" : "FAILED";

    if (!imeiOk || !clockOk || !signalKnown || !simReady || !registered ||
        !attachKnown || !attached || !fastBaudVerified)
    {
        return makeResult("GPRS", STATUS_FAIL, detail);
    }

    if (lowSignal)
    {
        return makeResult("GPRS", STATUS_WARN, detail);
    }

    return makeResult("GPRS", STATUS_PASS, detail);
}

// ---------------------------------------------------------------------------
// Serial menu and bridge mode
// ---------------------------------------------------------------------------
void printMenu()
{
    Serial.println();
    Serial.println("Commands:");
    Serial.println("  a = run full automatic factory sequence");
    Serial.println("  1 = RTC check");
    Serial.println("  2 = RS485 Modbus check");
    Serial.println("  3 = RS232 Modbus check");
    Serial.println("  4 = GPRS/LTE check");
    Serial.println("  5 = FR/meter Modbus check");
    Serial.println("  6 = Winbond SPI flash check");
    Serial.println("  7 = SPIFFS check");
    Serial.println("  8 = PSRAM check");
    Serial.println("  b = bridge USB Serial to GPRS modem, ESC exits");
    Serial.println("  ? = print this menu");
    Serial.println();
}

void startGprsBridge()
{
    if (detectedGprsBaud == 0)
    {
        openGprsAtBaud(GPRS_BAUD_PRIMARY);
    }

    if (detectedGprsBaud == 0)
    {
        openGprsAtBaud(GPRS_BAUD_FAST);
    }

    if (detectedGprsBaud == 0)
    {
        Serial.println("GPRS bridge not started because modem baud was not detected");
        return;
    }

    Serial.println();
    Serial.printf("GPRS bridge open at %lu baud. Press ESC to close.\n",
                  (unsigned long)detectedGprsBaud);
    gprsBridgeMode = true;
}

void serviceGprsBridge()
{
    while (Serial1.available())
    {
        Serial.write(Serial1.read());
    }

    while (Serial.available())
    {
        char c = (char)Serial.read();
        if (c == 27)
        {
            gprsBridgeMode = false;
            Serial.println();
            Serial.println("GPRS bridge closed");
            printMenu();
            return;
        }
        Serial1.write(c);
    }
}

bool switchIsOff(uint8_t switchState)
{
    return switchState == HIGH;
}

void printSwitchStateHeader(uint8_t switchState)
{
    Serial.println();
    printLine();
    if (switchIsOff(switchState))
    {
        Serial.println("SWITCH OFF SEQUENCE");
        Serial.println("Pin 38 is HIGH because INPUT_PULLUP is enabled");
        Serial.println("MUX_A0=LOW, MUX_A1=LOW, USB Serial=115200, GPRS UART=115200, FR UART=9600");
    }
    else
    {
        Serial.println("SWITCH ON SEQUENCE");
        Serial.println("Pin 38 is LOW because the switch is closed to ground");
        Serial.println("MUX_A0=HIGH, MUX_A1=LOW, USB Serial=115200, GPRS UART=115200, FR UART=9600");
    }
    printLine();
}

void openGprsSerialOnly(uint32_t baud)
{
    Serial1.end();
    delay(80);
    Serial1.begin(baud, SERIAL_8N1, GPRS_RX, GPRS_TX);
    delay(300);
    drainSerial(Serial1);
}

void configureSwitchProfile(FrBusMode bus)
{
    setupMux(bus);
    beginFrSerial();
    openGprsSerialOnly(GPRS_BAUD_PRIMARY);
    detectedGprsBaud = 0;
}

void waitForSwitchBootSettle()
{
    Serial.printf("Waiting %lu seconds before checks...\n",
                  (unsigned long)(SWITCH_BOOT_DELAY_MS / 1000UL));
    delay(SWITCH_BOOT_DELAY_MS);
}

void waitBetweenDiagnosticSteps()
{
    Serial.printf("Waiting %lu seconds before next check...\n",
                  (unsigned long)(TEST_STEP_DELAY_MS / 1000UL));
    delay(TEST_STEP_DELAY_MS);
}

void waitForSwitchState(bool wantOff)
{
    uint32_t lastPromptMs = 0;

    while (switchIsOff(digitalRead(SWITCH_PIN)) != wantOff)
    {
        if (lastPromptMs == 0 || (millis() - lastPromptMs) >= SWITCH_PROMPT_REPEAT_MS)
        {
            Serial.println();
            if (wantOff)
            {
                Serial.println("Please turn SWITCH OFF to start RS485/GPRS/RTC tests.");
            }
            else
            {
                Serial.println("OFF-side tests passed. Please turn SWITCH ON now.");
            }
            Serial.println("Waiting on switch pin 38...");
            lastPromptMs = millis();
        }
        delay(50);
    }

    delay(120);
}

void printUpdateGate(bool allowed)
{
    printLine();
    if (allowed)
    {
        Serial.println("ALL REQUIRED TESTS PASSED");
        Serial.println("All checks are done. Going to software update step.");
        Serial.print("Open ");
        Serial.print(UPDATE_URL);
        Serial.println(" and upload the final firmware.");
    }
    else
    {
        Serial.println("SOFTWARE UPDATE BLOCKED");
        Serial.println("One or more required checks failed. Fix the failed item, then run the test again.");
        Serial.print("Update URL will be allowed only after all required checks pass: ");
        Serial.println(UPDATE_URL);
    }
    printLine();
}

void runAutomatedFactorySequence()
{
    factorySequenceRunning = true;
    factorySequenceComplete = false;
    clearResults();

    bool allRequiredChecksPassed = true;

    Serial.println();
    printLine();
    Serial.println("AUTOMATIC HARDWARE TEST STARTED");
    Serial.println("Only the switch is manual. Keep switch OFF first, then turn it ON when asked.");
    printLine();

    waitForSwitchState(true);
    printSwitchStateHeader(HIGH);

    configureSwitchProfile(BUS_RS485);
    waitForSwitchBootSettle();

    Serial.println("STEP 1: RS485 check with switch OFF");
    recordFactoryResult(runRS485Check(), true, allRequiredChecksPassed);
    waitBetweenDiagnosticSteps();

    Serial.println("STEP 2: PSRAM check, print only");
    recordFactoryResult(runPsramCheck(), false, allRequiredChecksPassed);
    waitBetweenDiagnosticSteps();

    Serial.println("STEP 3: RTC check");
    recordFactoryResult(runRTCCheck(), true, allRequiredChecksPassed);
    waitBetweenDiagnosticSteps();

    Serial.println("STEP 4: Winbond flash check");
    recordFactoryResult(runWinbondCheck(), true, allRequiredChecksPassed);
    waitBetweenDiagnosticSteps();

    Serial.println("STEP 5: GPRS check, CSQ/clock/IMEI, set baud to 1 Mbps");
    recordFactoryResult(runGPRSFactoryCheck(), true, allRequiredChecksPassed);

    if (!allRequiredChecksPassed)
    {
        printSummary();
        printUpdateGate(false);
        factorySequenceRunning = false;
        return;
    }

    Serial.println();
    printLine();
    Serial.println("Switch-OFF checks passed.");
    Serial.println("Turn ON the switch to continue RS232 and FR checks.");
    printLine();

    waitForSwitchState(false);
    printSwitchStateHeader(LOW);

    configureSwitchProfile(BUS_RS232);
    Serial.printf("RS232/FR serial set to %lu baud.\n", (unsigned long)MODBUS_BAUD);
    waitForSwitchBootSettle();

    Serial.println("STEP 6: RS232 check with switch ON");
    recordFactoryResult(runRS232Check(), true, allRequiredChecksPassed);
    waitBetweenDiagnosticSteps();

    Serial.println("STEP 7: FR check with switch ON");
    TestResult frResult = runFRCheckOnBus(BUS_RS232);
    recordFactoryResult(frResult, true, allRequiredChecksPassed);
    if (frResult.status == STATUS_PASS)
    {
        Serial.println("FR OK");
    }
    else
    {
        Serial.println("FR NOT OK");
    }

    printSummary();
    printUpdateGate(allRequiredChecksPassed);

    factorySequenceComplete = allRequiredChecksPassed;
    factorySequenceRunning = false;
}

void runOneFromCommand(char command)
{
    switch (command)
    {
        case 'a':
        case 'A':
            runAutomatedFactorySequence();
            break;

        case '1':
            printResult(runRTCCheck());
            break;

        case '2':
            printResult(runRS485Check());
            break;

        case '3':
            printResult(runRS232Check());
            break;

        case '4':
            printResult(runGPRSCheck());
            break;

        case '5':
            printResult(runFRCheck());
            break;

        case '6':
            printResult(runWinbondCheck());
            break;

        case '7':
            printResult(runSPIFFSCheck());
            break;

        case '8':
            printResult(runPsramCheck());
            break;

        case 'b':
        case 'B':
            startGprsBridge();
            break;

        case '?':
            printMenu();
            break;

        case '\r':
        case '\n':
            break;

        default:
            Serial.println("Unknown command. Send ? for menu.");
            break;
    }
}

// ---------------------------------------------------------------------------
// Arduino setup / loop
// ---------------------------------------------------------------------------
void setup()
{
    pinMode(SWITCH_PIN, INPUT_PULLUP);
    pinMode(MUX_A0, OUTPUT);
    pinMode(MUX_A1, OUTPUT);

#if RS485_DE_RE_PIN >= 0
    pinMode(RS485_DE_RE_PIN, OUTPUT);
    setRS485Transmit(false);
#endif

    setupMux(BUS_RS485);

    Serial.begin(USB_BAUD);
    delay(1200);

    Serial.println();
    Serial.println("ESP32 Meter/Inverter Gateway Diagnostic");
    Serial.println("Booting...");

    beginI2C();
    beginFrSerial();
    beginWinbondSPI();

    printMenu();
    runAutomatedFactorySequence();
}

void loop()
{
    if (gprsBridgeMode)
    {
        serviceGprsBridge();
        return;
    }

    while (Serial.available())
    {
        runOneFromCommand((char)Serial.read());
    }
}

