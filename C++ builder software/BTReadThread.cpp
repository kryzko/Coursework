//---------------------------------------------------------------------------

#include <System.hpp>
#pragma hdrstop

#include "BTReadThread.h"
#include "TabbedTemplate.h"
#pragma package(smart_init)

extern AnsiString msg;
//---------------------------------------------------------------------------

__fastcall TBluetoothReadTH::TBluetoothReadTH(bool CreateSuspended,TBluetoothSocket* BTSocket)
	: TThread(CreateSuspended)
{
	Socket=BTSocket;
	dataFromArduino.Length = 64;
	Terminated=false;
	cmd=3;
}
//---------------------------------------------------------------------------
void __fastcall TBluetoothReadTH::Execute()
{

	AnsiString AllReceivedData;
	char *LastChar;

	while (!Terminated)
	{
		if(cmd==1)
		{
			try
			{
				Socket->Connect();
			}
			catch(...)
			{

            }

		}

		else if(cmd==2)
		{
			dataFromArduino=Socket->ReceiveData();

			if(dataFromArduino.Length>0)
			{
				StrReceived = TEncoding::ASCII->GetString(dataFromArduino);

				/*************************************/
				AllReceivedData+=StrReceived;

				msg=AllReceivedData;

				if(AllReceivedData.Length()>12)
				{

					AllReceivedData="";
					Sleep(100);
				}

				#ifndef __ANDROID__
				else
					AllReceivedData="";
				#endif
			}

			Sleep(100);
		}
	}


}
//---------------------------------------------------------------------------
