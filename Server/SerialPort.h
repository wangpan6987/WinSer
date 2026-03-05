#pragma once
#ifndef SERIALPORT_H
#define SERIALPORT_H

#define ARDUINO_WAIT_TIME 2000
#define MAX_DATA_LENGTH 255

/*
打开串口
#include "SerialPort.h"
#include <iostream>

char* portName = "\\\\.\\COM20";

//Declare a global object
SerialPort *arduino;

int main(void)
{
    arduino = new SerialPort(portName);
    std::cout << "is connected: " << arduino->isConnected() << std::endl;
}

发送数据
#define DATA_LENGTH 255

#include "SerialPort.h"
#include <iostream>

char* portName = "\\\\.\\COM20";

//Declare a global object
SerialPort *arduino;

//Here '\n' is a delimiter
char *sendString = "Hello World\n";

int main(void)
{
    arduino = new SerialPort(portName);
    if (arduino->isConnected()){
    bool hasWritten = arduino->writeSerialPort(sendString, DATA_LENGTH);
    if (hasWritten) std::cout << "Data Written Successfully" << std::endl;
    else std::cout << "Data was not written" << std::endl;
    }
}

接受数据
#define DATA_LENGTH 255

#include "SerialPort.h"
#include <iostream>

char* portName = "\\\\.\\COM20";

//Declare a global object
SerialPort *arduino;

//Here '\n' is a delimiter 
char receivedString[DATA_LENGTH];

int main(void)
{
	arduino = new SerialPort(portName);
	if (arduino->isConnected()) {
		int hasRead = arduino->readSerialPort(receivedString, DATA_LENGTH);
		if (hasRead) printf("%s", receivedString);
		else printf("Error occured reading data");
	}
}
*/

class SerialPort
{
public:
	SerialPort(const char *portName, UINT uBaund = 9600);
	~SerialPort();

	int readSerialPort(char *buffer, unsigned int buf_size);
	bool writeSerialPort(const char *buffer, unsigned int buf_size);
	bool isConnected();

private:
	bool connected;
	HANDLE handler;
};

#endif // SERIALPORT_H