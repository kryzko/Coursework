//---------------------------------------------------------------------------

#ifndef TabbedTemplateH
#define TabbedTemplateH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <FMX.Colors.hpp>
#include <FMX.Controls.hpp>
#include <FMX.Controls.Presentation.hpp>
#include <FMX.Layouts.hpp>
#include <FMX.ListBox.hpp>
#include <FMX.Memo.hpp>
#include <FMX.Memo.Types.hpp>
#include <FMX.ScrollBox.hpp>
#include <FMX.StdCtrls.hpp>
#include <FMX.TabControl.hpp>
#include <FMX.Types.hpp>
#include <System.Bluetooth.Components.hpp>
#include <System.Bluetooth.hpp>
#include <FMX.Controls.hpp>
#include <FMX.Forms.hpp>
#include <FMX.Gestures.hpp>
#include <FMX.StdCtrls.hpp>
#include <FMX.TabControl.hpp>
#include <FMX.Types.hpp>
#include <FMX.Controls.Presentation.hpp>
#include <FMX.ActnList.hpp>
#include <System.Actions.hpp>
#include <FMX.ListBox.hpp>
#include <FMX.DateTimeCtrls.hpp>
#include <FMX.Layouts.hpp>
#include <FMX.Edit.hpp>
#include <FMX.EditBox.hpp>
#include <FMX.NumberBox.hpp>
#include <System.Bluetooth.Components.hpp>
#include <System.Bluetooth.hpp>
#include <FMX.Memo.hpp>
#include <FMX.ScrollBox.hpp>
#include <FMX.Media.hpp>
#include <System.iniFiles.hpp>
#include <FMX.Memo.Types.hpp>
#include <FMX.Colors.hpp>
#include <FMX.Objects.hpp>
#include <FMX.ExtCtrls.hpp>
#include <IdBaseComponent.hpp>
#include <IdComponent.hpp>
#include <IdExplicitTLSClientServerBase.hpp>
#include <IdIMAP4.hpp>
#include <IdMessageClient.hpp>
#include <IdTCPClient.hpp>
#include <IdTCPConnection.hpp>
#include <FMX.Graphics.hpp>
//---------------------------------------------------------------------------
class TTabbedForm : public TForm
{
__published:	// IDE-managed Components
	TToolBar *HeaderToolBar;
	TLabel *ToolBarLabel;
	TTimer *TimerClock;
	TBluetooth *BluetoothLink;
	TLayout *LayoutMain;
	TTabControl *TabControlMain;
	TTabItem *MainMenu;
	TGroupBox *GroupBoxConexion;
	TButton *ButtonConnect;
	TComboBox *ComboBoxDevices;
	TComboBox *ComboBoxService;
	TButton *ButtonGetPaired;
	TButton *ButtonGetServices;
	TMemo *Memo1;
	TTabItem *SettingsMenu;
	TTabItem *UpravlenieMenu;
	TButton *ButtonDown;
	TButton *ButtonLeft;
	TButton *ButtonRight;
	TButton *ButtonUp;
	TRectangle *Rectangle1;
	TColorListBox *ColorListBox1;
	TButton *ButtonChangeTheme;
	TRectangle *Rectangle2;
	TRectangle *Rectangle3;
	TTrackBar *TrackBarSpeed;
	TCircle *Circle1;
	TLabel *LabelOfConnect;
	TButton *ButtonDisconnect;
	TCircle *Circle2;
	TTimer *Timer1;
	void __fastcall FormCreate(TObject *Sender);
	void __fastcall GetPairedDevices(TObject *Sender);
	void __fastcall FormShow(TObject *Sender);
	void __fastcall ButtonConnectClick(TObject *Sender);
	void __fastcall ComboBoxDevicesChange(TObject *Sender);
	void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
	void __fastcall ComboBoxServiceChange(TObject *Sender);
	void __fastcall ButtonGetPairedClick(TObject *Sender);
	void __fastcall ButtonGetServicesClick(TObject *Sender);
	void __fastcall FormKeyDown(TObject *Sender, WORD &Key, System::WideChar &KeyChar,
          TShiftState Shift);
	void __fastcall FormKeyUp(TObject *Sender, WORD &Key, System::WideChar &KeyChar,
		  TShiftState Shift);
	void __fastcall ButtonChangeThemeClick(TObject *Sender);
	void __fastcall TimerClockTimer(TObject *Sender);
	void __fastcall TrackBarSpeedChange(TObject *Sender);
	void __fastcall ButtonDisconnectClick(TObject *Sender);
	void __fastcall ButtonUpMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift,
		  float X, float Y);
	void __fastcall ButtonUpMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift,
		  float X, float Y);
	void __fastcall ButtonRightMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift,
          float X, float Y);
	void __fastcall ButtonRightMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift,
          float X, float Y);
	void __fastcall ButtonDownMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift,
          float X, float Y);
	void __fastcall ButtonDownMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift,
		  float X, float Y);
	void __fastcall ButtonLeftMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift,
		  float X, float Y);
	void __fastcall ButtonLeftMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift,
          float X, float Y);
	void __fastcall Timer1Timer(TObject *Sender);



private:	// User declarations
	//TStringList *FPairedDevices;       // keep the list of pairing devices
	TBluetoothManager *BlueManager;
	TBluetoothDeviceList *FPairedDevices;
	TBluetoothAdapter *BlueAdapter;
	TBluetoothSocket *BlueSocket;
	//TBluetoothReadTH *BlueReadThread;

public:		// User declarations
	__fastcall TTabbedForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TTabbedForm *TabbedForm;

//extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
