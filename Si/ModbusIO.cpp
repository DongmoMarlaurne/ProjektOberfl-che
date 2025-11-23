/*! @file ModbusIO.cpp
 * @author Sascha Heimfarth
 */

#include "Convert2K.h"
#include "ModbusIO.h"
#include "ModbusIOException.h"
using namespace std;

namespace Modbus
{
    void bitView(uint16_t value)
    {
        for (int i=0; i < 16; i++)
        {
            cout << "bit " << i << ": " << ((value & 1 << i) >> i) << endl;
        }
    }

    IO::IO(const char* ip, int port)
    {
        this->ctx = modbus_new_tcp(ip, port); //erstellt eine neue Modbus TCP instance
        //Prüft ob die Inizialisierung funktioniert hat.
        if (this->ctx == nullptr) {
            cerr << "Unable to create the modbus.so context" << endl;
            throw Exception::MissingLibraryError;
        }
        //Prüft ob eine Verbindung aufgebaut wurde.
        if (modbus_connect(this->ctx) == -1) {
            cerr << "Connection failed: " << modbus_strerror(errno) << endl;
            throw Exception::ConnectError;
        }
    }
    IO::~IO()
    {
        //Schließe Verbindung
        modbus_close(ctx);
        //Gebe Resourcen frei
        modbus_free(ctx);
    }

    void IO::readBits(int address, uint8_t* dest, const int count)
    {
        int rc = modbus_read_bits(this->ctx, address,  count, (uint8_t*) dest);
        //Prüfung ob das lesen erfolgreich war.
        if (rc == -1) {
            cerr << "Failed to read bits: " << modbus_strerror(errno) << endl;
            throw Exception::ReadError;
        }
    }
    void IO::writeBit(int address, const bool &value)
    {
        int rc = modbus_write_bit(this->ctx, address, value);
        //Prüft ob schreiben erfolgreich war.
        if (rc == -1)
        {
            cerr << "Failed to write bit: " << modbus_strerror(errno) << endl;
            throw Exception::WriteError;
        }

    }
    void IO::writeBits(int address, bool* src, const int count)
    {
        int rc = modbus_write_bits(this->ctx, address, count, (uint8_t*) src);
        //Prüfung ob das schreiben erfolgreich war.
        if (rc == -1) {
            cerr << "Failed to write bits: " << modbus_strerror(errno) << endl;
            throw Exception::WriteError;
        }
    }

    void IO::writeRegister(int address, const uint16_t &value)
    {
        int rc = modbus_write_register(this->ctx, address, value);
        //Prüfe ob das schreiben erfolgreich war.
        if (rc == -1)
        {
            cerr << "Failed to write register: " << modbus_strerror(errno) << endl;
            throw Exception::WriteError;
        }
    }

    void IO::readRegisters(int address, uint16_t *dest, const int count)
    {
        int rc = modbus_read_registers(this->ctx, address, count, dest);
        //Prüfe ob das lesen erfolgreich war.
        if (rc == -1)
        {
            cerr << "Failed to read registers: " << modbus_strerror(errno) << endl;
            throw Exception::ReadError;
        }
    }

    void IO::readAnalog(int address, float *dest, int count)
    {
       // Dynamically allocate the array to avoid the constant expression requirement
       uint16_t* uint16_registers = new uint16_t[count];
       
       // Kopiert die Wert der Register in das uint16_t array
       this->readRegisters(address, uint16_registers, count);
       
       // Geht Bit für Bit durch
       for (int i = 0; i < count; i++)
       {
           // Convertiert 16Bit 2K Wert zu einem Vorzeichenhaften Float
           dest[i] = ConvertFrom2K(uint16_registers[i], IO::MAX_VOLTAGE);
       }
       
       // Free the dynamically allocated memory
       delete[] uint16_registers;
    }

    void IO::writeAnalog(int address, float value)
    {
        //Convertiert Vorzeichenhaftes Float zu 16Bit 2K-Wert und schreibt
        //diesen in das Register an dieser Adresse
        this->writeRegister(address, ConvertTo2K(value, IO::MAX_VOLTAGE));
    }

    void IO::readAnalog(int address, float *dest, int count)
    {
        uint16_t* uint16_registers = new uint16_t[count];
        // Kopiert die Wert der Register in das uint16_t array
        this->readRegisters(address, uint16_registers, count);
        // Geht Bit für Bit durch
        for (int i = 0; i < count; i++)
        {
            // Convertiert 16Bit 2K Wert zu einem Vorzeichenhaften Float
            dest[i] = ConvertFrom2K(uint16_registers[i], IO::MAX_VOLTAGE);
        }
        // Free the dynamically allocated memory
        delete[] uint16_registers;
    }

    void IO::writeRegisters(int address, uint16_t *src, int count)
    {
        int rc = modbus_write_registers(this->ctx, address, count, src);
        //Prüfe ob das schreiben erfolgreich war.
        if (rc == -1) {
            std::cerr << "Failed to write registers: " << modbus_strerror(errno) << std::endl;
            throw Exception::WriteError;
        }
    }
}
