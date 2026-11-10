#include<iostream>
#include <cstdint>
#include <cctype>
#include <string>
#include "Machine.h"
#include <fstream>
#include "Instruction.h"
#include <memory>
using namespace std;
void Machine:: Set_PC(uint16_t address)
{pc=address;}

void Machine::  Increment_PC()
{pc+=2;}

uint16_t  Machine:: Get_PC()
{return pc;}

Memory & Machine:: Get_Memory()
{return memory;}

Register & Machine:: Get_Register()
{return registers;}

Screen &  Machine:: Get_Screen()
{return screen;}

void  Machine:: Stop()
{stopped=true;}

void Machine::Reset()
{
    pc=0;
    stopped=false;
    registers.clear();
    memory.clear();
    screen.clear();
}

bool Machine::Load_Program(const string &filename,uint8_t start_address)
{
    ifstream file(filename);
    int address =start_address;

    if(!file.is_open())
    {
        cout<<"Cannot open file "<<filename<<"\n";
        return false;
    }

    string token;
    while (file>> token)
    {
        if (token.size()>2 && token[0]=='0' &&(token[1]=='x' || token[1]=='X'))
            token=token.substr(2);

        if (token.size()!=2 && token.size()!=4)
        {
            cout<<"Wrong token size : "<<token<<endl;
            return false;
        }
        for (char c: token)
        {
            if (!(isxdigit(uint8_t(c))))
            {
                cout<<"This token is not valid hexadecimal : "<<token<<endl;
                return false;
            }
        }

        int values_num=token.size()/2;
        if (values_num+address>256)
        {
            cout<<"Error : Program doesn't fit in memory \n";
            return false;
        }
        int values=stoi(token,0,16);

        if (values_num==2)
        {
            memory.write(address,(values>>8) & 0xFF);
            memory.write(address+1,(values) & 0xFF);
        }
        else
            memory.write(address,(values));

        address+=values_num;
    }
    pc = start_address;
    stopped=false;

    return true;
}

void Machine ::Run()
{
    stopped=false;
    while (! stopped)
    {
        if (pc>254)
        {
            cout<<"Error : PC is out of range\n";
            break;
        }

        uint8_t op_code=(memory.read(pc)>>4) & 0xF;
        unique_ptr<Instruction> ins = createInstruction(op_code);
        if (ins==nullptr)
        {
            if (op_code==0)
                ;
            else
                cout<<"Invalid opcode at PC = "<<int(pc)<<endl;
            break;

        }

        ins->fetch(*this);

        Increment_PC();
        ins->decode();
        if (!(ins->validate()))
        {
            cout<<"Invalid Instruction at PC = "<<int(pc-2)<<endl;
            break;
        }
        ins->execute(*this);


    }
}


