#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sstream>
using namespace std;

struct Instructions
{
    string inst;
    int code;
    int functionCode;
};

struct RegTable
{
    string reg;
    int address;
};

int main()
{
    //five instructions 
    Instructions instr[5] =
    {
        {"add", 0, 32},
        {"addi", 8, -1},
        {"sub", 0, 34},
        {"lw", 35, -1},
        {"sw", 43, -1}
    };

    // Six registers are listed in the assignment, so the table has six entries.
    RegTable registers[6] =
    {
        {"$0", 0},
        {"$t0", 8},
        {"$t1", 9},
        {"$t2", 10},
        {"$s0", 16},
        {"$s1", 17}
    };

    ifstream input("test.txt");
    if (!input)
    {
        cout << "Error opening test.txt." << endl;
        return 1;
    }

    string hex;
    while (input >> hex)
    {
        // Accept either 0x... or x... hexadecimal input.
        if (hex.size() >= 2 && hex[0] == '0' &&
            (hex[1] == 'x' || hex[1] == 'X'))
            hex = hex.substr(2);
        else if (!hex.empty() && (hex[0] == 'x' || hex[0] == 'X'))
            hex = hex.substr(1);

        unsigned int machine;
        try
        {
            machine = static_cast<unsigned int>(stoul(hex, nullptr, 16));
        }
        catch (...)
        {
            cout << "Invalid machine instruction." << endl;
            continue;
        }

        int opcode = (machine >> 26) & 0x3F;
        int rs = (machine >> 21) & 0x1F;
        int rt = (machine >> 16) & 0x1F;
        int rd = (machine >> 11) & 0x1F;
        int funct = machine & 0x3F;
        int immediate = static_cast<short>(machine & 0xFFFF);

        string name = "";
        string regRS = "";
        string regRT = "";
        string regRD = "";

        for (int i = 0; i < 5; i++)
        {
            if (opcode == instr[i].code &&
                (opcode != 0 || funct == instr[i].functionCode))
            {
                name = instr[i].inst;
                break;
            }
        }

        for (int i = 0; i < 6; i++)
        {
            if (rs == registers[i].address)
                regRS = registers[i].reg;
            if (rt == registers[i].address)
                regRT = registers[i].reg;
            if (rd == registers[i].address)
                regRD = registers[i].reg;
        }

        if (name == "add" || name == "sub")
        {
            if (regRS.empty() || regRT.empty() || regRD.empty())
                cout << "Unsupported register." << endl;
            else
                cout << name << " " << regRD << ", "
                     << regRS << ", " << regRT << endl;
        }
        else if (name == "addi")
        {
            if (regRS.empty() || regRT.empty())
                cout << "Unsupported register." << endl;
            else
                cout << name << " " << regRT << ", "
                     << regRS << ", " << immediate << endl;
        }
        else if (name == "lw" || name == "sw")
        {
            if (regRS.empty() || regRT.empty())
                cout << "Unsupported register." << endl;
            else
                cout << name << " " << regRT << ", "
                     << immediate << "(" << regRS << ")" << endl;
        }
        else
        {
            cout << "Unknown instruction." << endl;
        }
    }

    input.close();
    return 0;
}