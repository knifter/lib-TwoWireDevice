
#ifndef __TWOWIREDEVICE_H
#define __TWOWIREDEVICE_H

#include <stdint.h>
#include <Wire.h>
#include <Arduino.h>

// Devices not specifying their max clock will make the bus default to 400 kHz
#define TWOWIRE_DEFAULT_MAX_CLOCK   400000

// Highest clock the platform supports: start the bus at this speed, each device's begin() lowers it
#ifndef TWOWIRE_BUS_MAX_CLOCK
    #if defined(ARDUINO_ARCH_ESP32)
        #define TWOWIRE_BUS_MAX_CLOCK   1000000     // Arduino-ESP32 clamps higher values to 1 MHz
    #else
        #define TWOWIRE_BUS_MAX_CLOCK   400000
    #endif
#endif

/* Adafruit uses the _LE (little-endian) suffix for _LM
 */

class TwoWireDevice
{
    public:
        TwoWireDevice(TwoWire& wire, const uint8_t addr) : _i2caddr(addr), _wire(wire) {};
        TwoWireDevice(const uint8_t addr) : _i2caddr(addr), _wire(Wire) {};
        virtual ~TwoWireDevice() {};
        
        bool begin(uint8_t address = 0);
        bool ping();

        virtual uint32_t max_clock() const { return TWOWIRE_DEFAULT_MAX_CLOCK; };

        enum error_t : uint8_t
        {
            ERROR_OK = 0,
            ERROR_DATALONG,         // 1    Too much data?
            ERROR_NACK_ADDR,        // 2    Device did not ack on address write
            ERROR_NACK_DATA,        // 3    Device did not ack a data byte we sent
            ERROR_OTHER,            // 4
            ERROR_TIMEOUT,          // 5
            ERROR_MEMORY,           // 6
            ERROR_CONTINUE,         // 7
            ERROR_NO_BEGIN,         // 8    No beginTransaction called (internal)
            ERROR_SHORTREAD = 32,   // 32    (This lib only)
            ERROR_NO_BEGIN_BUS,     // 33    Wire.begin() was not called before device.begin()
        };
        error_t     last_error() const;
        const char* last_error_text() const;

    protected:
        // Read/Write plain data / Building blocks
        bool      read(uint8_t* buf, const uint8_t num);
        void	  write(const uint8_t* buf, const uint8_t num);
        bool 	  readreg(const uint8_t reg, uint8_t *buf, const uint8_t num);
        void 	  writereg(const uint8_t reg, const uint8_t *buf, const uint8_t num);
        inline void writereg0(const uint8_t reg) { write8(reg); };

        // 8-bit
        uint8_t   read8();
        void      write8(const uint8_t data);

        uint8_t   readreg8(const uint8_t reg);
        void      writereg8(const uint8_t reg, const uint8_t value);

        // 16-bit
        uint16_t  read16_ML();
        void      write16_ML(const uint16_t data);

        uint16_t  read16_LM();
        void      write16_LM(const uint16_t data);

        uint16_t  readreg16_ML(const uint8_t reg);
        void      writereg16_ML(const uint8_t reg, const uint16_t value);

        uint16_t  readreg16_LM(const uint8_t reg);
        void      writereg16_LM(const uint8_t reg, const uint16_t value);

        // 24-bit data/registers
        uint32_t  read24_ML();
        // 	void      write24_ML(const uint32_t data);

        uint32_t  read24_LM();
        // 	void	  write24_LM(const uint32_t data);

        uint32_t  readreg24_LM(const uint8_t reg);
        //         void      writereg24_ML(const uint8_t reg, const uint32_t value);

        uint32_t  readreg24_ML(const uint8_t reg);
        //         void      writereg24_ML(const uint8_t reg, const uint32_t value);

        // Members
        uint8_t _i2caddr;
        uint8_t _last_error = 0;
        TwoWire& _wire;

    private:
        void _beginTransmission();
        uint8_t _endTransmission(const bool stop = true);
        void _writeRegAddr(const uint8_t reg);
        uint8_t _requestFrom(uint8_t len);

    public: // more readable errors if public
        // TwoWireDevices are by default not copyable
        TwoWireDevice(const TwoWireDevice&) = delete;
        TwoWireDevice& operator=(const TwoWireDevice&) = delete;
};

#endif //__TWOWIREDEVICE_H
