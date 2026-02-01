//---------------------------------------------------------------------------

#include <fmx.h>
#include <System.UITypes.hpp>
#include <System.SysUtils.hpp>

#pragma hdrstop

#include "TabbedTemplate.h"
#include "BTReadThread.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.fmx"

TTabbedForm *TabbedForm;
TBluetoothReadTH *BlueReadThread;
TBluetoothDevice * LDevice;
TBluetoothServiceList *LServices;

AnsiString msg;

//---------------------------------------------------------------------------
__fastcall TTabbedForm::TTabbedForm(TComponent* Owner)
	: TForm(Owner)
{
}

//--------------------------------------------------------------------------
void __fastcall TTabbedForm::FormCreate(TObject *Sender)
{
	BluetoothLink->SocketTimeout=10000;
}
//---------------------------------------------------------------------------


void __fastcall TTabbedForm::FormShow(TObject *Sender)
{
	TabbedForm->Caption="Управление машинкой на Arduino";
}

//---------------------------------------------------------------------------
void __fastcall TTabbedForm::GetPairedDevices(TObject *Sender)
{
	try
		{
				BlueManager = TBluetoothManager::Current;
				BlueAdapter = BlueManager->CurrentAdapter;

				if(BlueManager->ConnectionState == TBluetoothConnectionState::Connected)
				{

						 Memo1->Lines->Add(L"Ваше блютуз устройство: '" + BlueManager->CurrentAdapter->AdapterName);
						ComboBoxDevices->Clear();
						FPairedDevices = BlueManager->GetPairedDevices();
						if(FPairedDevices->Count > 0)
						{
								for(int i = 0; i < FPairedDevices->Count; i++)
								{
										ComboBoxDevices->Items->Add(FPairedDevices->Items[i]->DeviceName);
								}
								if(ComboBoxDevices->Count > 0)
										ComboBoxDevices->ItemIndex = 0;
						}
						else
						{
								Memo1->Lines->Add(L"Нет сопряженных устройств");
						}
				}
				else
				{
						Memo1->Lines->Add(L"Блютуз устройство не подключено");
				}

		}
		catch (Exception &ex)
        {
                ShowMessage(ex.Message);
        }
}

//---------------------------------------------------------------------------


void __fastcall TTabbedForm::ButtonConnectClick(TObject *Sender)
{
	UnicodeString strServiceGUID = ComboBoxService->Items->Strings[ComboBoxService->ItemIndex];

	LDevice = FPairedDevices->Items[ComboBoxService->ItemIndex];
	Memo1->Lines->Add(L"get ready to connect to service: " + strServiceGUID);
	Memo1->GoToTextEnd();

	BlueSocket = LDevice->CreateClientSocket(StringToGUID(strServiceGUID), false);

	if(BlueSocket != NULL)
	{
		try
		{

			BlueSocket->Connect();  //connected

			BlueReadThread = new TBluetoothReadTH(false,BlueSocket);

			ButtonConnect->Enabled=false;
			ButtonGetPaired->Enabled=false;
			ButtonGetServices->Enabled=false;
			ButtonDisconnect->Enabled = true;
			BlueReadThread->cmd=2;
			LabelOfConnect->Text="Connected";
			Circle1->Fill->Color = 4286381056;
			Circle2->Fill->Color = 4286381056;
			String cmd="q";
			TBytes ToSend = TEncoding::ANSI->GetBytes(cmd);
			ToSend = TEncoding::ANSI->GetBytes(cmd);
			BlueSocket->SendData(ToSend);
			Timer1->Interval = 1;

		}
		catch(...)
		{
			delete BlueSocket;
			BlueSocket = NULL;
			ButtonConnect->Enabled=true;
			ButtonGetPaired->Enabled=true;
			ButtonGetServices->Enabled=true;

		}

	}
	else
	{
		ShowMessage(L"Тайм-аут, подождите 15 секунд+-");
	}
	UpravlenieMenu->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TTabbedForm::ComboBoxDevicesChange(TObject *Sender)
{
	ComboBoxService->Clear();
	if(ComboBoxDevices->ItemIndex > -1)
	{
		 LDevice = FPairedDevices->Items[ComboBoxDevices->ItemIndex];
		 LServices = LDevice->GetServices();
		 for(int i=0; i<LServices->Count; i++)
		{
			ComboBoxService->Items->Add(GUIDToString(LServices->Items[i].UUID));
		}
		if(ComboBoxService->Count > 0)
			ComboBoxService->ItemIndex = 0;
	}
	else
	{
		ShowMessage(L"Выберите устройство из списка сопряженных");
	}
}

//------------------------MY FUNCTIONS -------------------------
void __fastcall TTabbedForm::FormClose(TObject *Sender, TCloseAction &Action)
{
	if(BlueSocket != NULL)
	{
		try
		{
			BlueReadThread->Terminated=true;
			BlueReadThread->cmd=3;

			BlueSocket->Close();
			BlueSocket->Free();
		}
		catch(...)
		{

		}

	}
}

//---------------------------------------------------------------------------

void __fastcall TTabbedForm::ComboBoxServiceChange(TObject *Sender)
{
	ButtonConnect->Enabled=true;
}

//---------------------------------------------------------------------------

void __fastcall TTabbedForm::ButtonGetPairedClick(TObject *Sender)
{
	GetPairedDevices(Sender);
}
//---------------------------------------------------------------------------

void __fastcall TTabbedForm::ButtonGetServicesClick(TObject *Sender)
{
	ComboBoxService->Clear();
	if(ComboBoxDevices->ItemIndex > -1)
	{
		LDevice = FPairedDevices->Items[ComboBoxDevices->ItemIndex];
		LServices = LDevice->GetServices();
		for(int i=0; i<LServices->Count; i++)
		{
			ComboBoxService->Items->Add(GUIDToString(LServices->Items[i].UUID));
		}
		if(ComboBoxService->Count > 0)
			ComboBoxService->ItemIndex = 0;
	}
	else
	{
		ShowMessage(L"Select a device from paired list");
	}
}
//---------------------------------------------------------------------------

void __fastcall TTabbedForm::FormKeyDown(TObject *Sender, WORD &Key, System::WideChar &KeyChar,
		  TShiftState Shift)
{
	 if(Key == VK_LEFT) {
	  String cmd="L";
	  TBytes ToSend = TEncoding::ANSI->GetBytes(cmd);
	  ToSend = TEncoding::ANSI->GetBytes(cmd);
	  BlueSocket->SendData(ToSend);
	}


	if(Key == VK_RIGHT){
	  String cmd="R";
	  TBytes ToSend = TEncoding::ANSI->GetBytes(cmd);
	  ToSend = TEncoding::ANSI->GetBytes(cmd);
	  BlueSocket->SendData(ToSend);
	}

	if(Key == VK_UP){
	  String cmd="F";
	  TBytes ToSend = TEncoding::ANSI->GetBytes(cmd);
	  ToSend = TEncoding::ANSI->GetBytes(cmd);
	  BlueSocket->SendData(ToSend);
	}

	if(Key == VK_DOWN){
	  String cmd="B";
	  TBytes ToSend = TEncoding::ANSI->GetBytes(cmd);
	  ToSend = TEncoding::ANSI->GetBytes(cmd);
	  BlueSocket->SendData(ToSend);
	}

}
//---------------------------------------------------------------------------

void __fastcall TTabbedForm::FormKeyUp(TObject *Sender, WORD &Key, System::WideChar &KeyChar,
		  TShiftState Shift)
{
	  String cmd="S";
	  TBytes ToSend = TEncoding::ANSI->GetBytes(cmd);
	  ToSend = TEncoding::ANSI->GetBytes(cmd);
	  BlueSocket->SendData(ToSend);
}
//---------------------------------------------------------------------------

void __fastcall TTabbedForm::ButtonChangeThemeClick(TObject *Sender)
{
ToolBarLabel->TextSettings->FontColor =ColorListBox1->Color;
Rectangle1->Fill->Color = ColorListBox1->Color;
Rectangle2->Fill->Color = ColorListBox1->Color;
Rectangle3->Fill->Color = ColorListBox1->Color;
}
//---------------------------------------------------------------------------

void __fastcall TTabbedForm::TimerClockTimer(TObject *Sender)
{
ButtonDown->Position->X= (HeaderToolBar->Width)/2-25;
ButtonDown->Position->Y= (HeaderToolBar->Height)/2+70+100;

ButtonLeft->Position->X= (HeaderToolBar->Width)/2 - 70-25;
ButtonLeft->Position->Y= (HeaderToolBar->Height)/2+100;

ButtonRight->Position->X= (HeaderToolBar->Width)/2 + 70-25;
ButtonRight->Position->Y= (HeaderToolBar->Height)/2+100;

ButtonUp->Position->X= (HeaderToolBar->Width)/2-25 ;
ButtonUp->Position->Y= (HeaderToolBar->Height)/2 - 70+100;

Circle2->Position->X = (HeaderToolBar->Width)/2-65;

GroupBoxConexion->Position->X = (HeaderToolBar->Width)/2-190;
Circle1->Position->X =  (HeaderToolBar->Width)/2-170;
LabelOfConnect->Position->X = (HeaderToolBar->Width)/2-116;
Memo1->Position->X = (HeaderToolBar->Width)/2-170;
ButtonChangeTheme->Position->X = (HeaderToolBar->Width)/2-85;
ColorListBox1->Position->X = (HeaderToolBar->Width)/2-85;


TrackBarSpeed->Position->X= (HeaderToolBar->Width)/2-80;

}
//---------------------------------------------------------------------------

void __fastcall TTabbedForm::TrackBarSpeedChange(TObject *Sender)
{

int temp = (int)TrackBarSpeed->Value;
if(temp == 10)
{
 String cmd="q";
	  TBytes ToSend = TEncoding::ANSI->GetBytes(cmd);
	  ToSend = TEncoding::ANSI->GetBytes(cmd);
	  BlueSocket->SendData(ToSend);
}
else
{
 String cmd=IntToStr(temp);
	  TBytes ToSend = TEncoding::ANSI->GetBytes(cmd);
	  ToSend = TEncoding::ANSI->GetBytes(cmd);
	  BlueSocket->SendData(ToSend);
}
}
//---------------------------------------------------------------------------

void __fastcall TTabbedForm::ButtonDisconnectClick(TObject *Sender)
{
Timer1->Interval = 0;
ButtonGetPaired->Enabled=true;
ButtonGetServices->Enabled=true;
BlueReadThread->Terminated=true;
BlueReadThread->cmd=3;

BlueSocket->Close();
BlueSocket->Free();


LabelOfConnect->Text="Not Connected";
Circle1->Fill->Color = 4292613180;
Circle2->Fill->Color = 4292613180;
ButtonConnect->Enabled = false;
UpravlenieMenu->Enabled = false;
ButtonDisconnect->Enabled = false;
}
//---------------------------------------------------------------------------

void __fastcall TTabbedForm::ButtonUpMouseDown(TObject *Sender, TMouseButton Button,
		  TShiftState Shift, float X, float Y)
{
String cmd="F";
	  TBytes ToSend = TEncoding::ANSI->GetBytes(cmd);
	  ToSend = TEncoding::ANSI->GetBytes(cmd);
	  BlueSocket->SendData(ToSend);
}
//---------------------------------------------------------------------------

void __fastcall TTabbedForm::ButtonUpMouseUp(TObject *Sender, TMouseButton Button,
		  TShiftState Shift, float X, float Y)
{
String cmd="S";
	  TBytes ToSend = TEncoding::ANSI->GetBytes(cmd);
	  ToSend = TEncoding::ANSI->GetBytes(cmd);
	  BlueSocket->SendData(ToSend);
}
//---------------------------------------------------------------------------

void __fastcall TTabbedForm::ButtonRightMouseUp(TObject *Sender, TMouseButton Button,
		  TShiftState Shift, float X, float Y)
{
String cmd="S";
	  TBytes ToSend = TEncoding::ANSI->GetBytes(cmd);
	  ToSend = TEncoding::ANSI->GetBytes(cmd);
	  BlueSocket->SendData(ToSend);
}
//---------------------------------------------------------------------------

void __fastcall TTabbedForm::ButtonRightMouseDown(TObject *Sender, TMouseButton Button,
          TShiftState Shift, float X, float Y)
{
String cmd="R";
	  TBytes ToSend = TEncoding::ANSI->GetBytes(cmd);
	  ToSend = TEncoding::ANSI->GetBytes(cmd);
	  BlueSocket->SendData(ToSend);
}
//---------------------------------------------------------------------------

void __fastcall TTabbedForm::ButtonDownMouseDown(TObject *Sender, TMouseButton Button,
          TShiftState Shift, float X, float Y)
{
String cmd="B";
	  TBytes ToSend = TEncoding::ANSI->GetBytes(cmd);
	  ToSend = TEncoding::ANSI->GetBytes(cmd);
	  BlueSocket->SendData(ToSend);
}
//---------------------------------------------------------------------------

void __fastcall TTabbedForm::ButtonDownMouseUp(TObject *Sender, TMouseButton Button,
          TShiftState Shift, float X, float Y)
{
String cmd="S";
	  TBytes ToSend = TEncoding::ANSI->GetBytes(cmd);
	  ToSend = TEncoding::ANSI->GetBytes(cmd);
	  BlueSocket->SendData(ToSend);
}
//---------------------------------------------------------------------------

void __fastcall TTabbedForm::ButtonLeftMouseUp(TObject *Sender, TMouseButton Button,
          TShiftState Shift, float X, float Y)
{
String cmd="S";
	  TBytes ToSend = TEncoding::ANSI->GetBytes(cmd);
	  ToSend = TEncoding::ANSI->GetBytes(cmd);
	  BlueSocket->SendData(ToSend);
}
//---------------------------------------------------------------------------

void __fastcall TTabbedForm::ButtonLeftMouseDown(TObject *Sender, TMouseButton Button,
		  TShiftState Shift, float X, float Y)
{
String cmd="L";
	  TBytes ToSend = TEncoding::ANSI->GetBytes(cmd);
	  ToSend = TEncoding::ANSI->GetBytes(cmd);
	  BlueSocket->SendData(ToSend);
}
//---------------------------------------------------------------------------


void __fastcall TTabbedForm::Timer1Timer(TObject *Sender)
{
if(BlueSocket->Connected == true)
{
LabelOfConnect->Text="Connected";
Circle1->Fill->Color = 4286381056;
Circle2->Fill->Color = 4286381056;
}
else
{
Timer1->Interval = 0;
LabelOfConnect->Text="Not Connected";
Circle1->Fill->Color = 4292613180;
Circle2->Fill->Color = 4292613180;

ButtonGetPaired->Enabled=true;
ButtonGetServices->Enabled=true;
BlueReadThread->Terminated=true;
BlueReadThread->cmd=3;

BlueSocket->Close();
BlueSocket->Free();

ButtonConnect->Enabled = false;
UpravlenieMenu->Enabled = false;
ButtonDisconnect->Enabled = false;
}
}
//---------------------------------------------------------------------------

