; CLW file contains information for the MFC ClassWizard

[General Info]
Version=1
LastClass=CXPreplayView
LastTemplate=CDialog
NewFileInclude1=#include "stdafx.h"
NewFileInclude2=#include "XPreplay.h"
LastPage=0

ClassCount=7
Class1=CXPreplayApp
Class2=CXPreplayDoc
Class3=CXPreplayView
Class4=CMainFrame

ResourceCount=6
Resource1=IDD_ABOUTBOX
Resource2=IDR_MAINFRAME
Class5=CAboutDlg
Resource3=IDD_SLIDERBAR (English (U.S.))
Resource4=IDD_ABOUTBOX (English (U.S.))
Class6=CProperties
Resource5=IDR_MAINFRAME (English (U.S.))
Class7=CSliderBar
Resource6=IDD_PROPERTIES

[CLS:CXPreplayApp]
Type=0
HeaderFile=XPreplay.h
ImplementationFile=XPreplay.cpp
Filter=N

[CLS:CXPreplayDoc]
Type=0
HeaderFile=XPreplayDoc.h
ImplementationFile=XPreplayDoc.cpp
Filter=N
BaseClass=CDocument
VirtualFilter=DC
LastObject=CXPreplayDoc

[CLS:CXPreplayView]
Type=0
HeaderFile=XPreplayView.h
ImplementationFile=XPreplayView.cpp
Filter=C
LastObject=CXPreplayView
BaseClass=CScrollView
VirtualFilter=VWC

[CLS:CMainFrame]
Type=0
HeaderFile=MainFrm.h
ImplementationFile=MainFrm.cpp
Filter=T
BaseClass=CFrameWnd
VirtualFilter=fWC
LastObject=CMainFrame



[CLS:CAboutDlg]
Type=0
HeaderFile=XPreplay.cpp
ImplementationFile=XPreplay.cpp
Filter=D
LastObject=IDC_STATIC_URL1

[DLG:IDD_ABOUTBOX]
Type=1
ControlCount=4
Control1=IDC_STATIC,static,1342177283
Control2=IDC_STATIC,static,1342308352
Control3=IDC_STATIC,static,1342308352
Control4=IDOK,button,1342373889
Class=CAboutDlg

[MNU:IDR_MAINFRAME]
Type=1
Class=CMainFrame
Command3=ID_FILE_SAVE
Command4=ID_FILE_SAVE_AS
Command5=ID_FILE_MRU_FILE1
Command6=ID_APP_EXIT
Command10=ID_EDIT_PASTE
Command11=ID_VIEW_TOOLBAR
Command12=ID_VIEW_STATUS_BAR
Command13=ID_APP_ABOUT
CommandCount=13
Command1=ID_FILE_NEW
Command2=ID_FILE_OPEN
Command7=ID_EDIT_UNDO
Command8=ID_EDIT_CUT
Command9=ID_EDIT_COPY

[ACL:IDR_MAINFRAME]
Type=1
Class=CMainFrame
Command1=ID_FILE_NEW
Command2=ID_FILE_OPEN
Command3=ID_FILE_SAVE
Command5=ID_EDIT_CUT
Command6=ID_EDIT_COPY
Command7=ID_EDIT_PASTE
Command8=ID_EDIT_UNDO
Command9=ID_EDIT_CUT
Command10=ID_EDIT_COPY
Command11=ID_EDIT_PASTE
Command12=ID_NEXT_PANE
CommandCount=13
Command4=ID_EDIT_UNDO
Command13=ID_PREV_PANE


[TB:IDR_MAINFRAME (English (U.S.))]
Type=1
Class=?
Command1=IDT_TOSTART
Command2=IDT_REWIND
Command3=IDT_REVERSE
Command4=IDT_SLOWBACK
Command5=IDT_SLOWPLAY
Command6=IDT_PLAY
Command7=IDT_FORWARD
Command8=IDT_TOEND
Command9=IDT_STOP
Command10=IDT_PAUSE
Command11=IDT_STARTFRAME
Command12=IDT_ENDFRAME
CommandCount=12

[MNU:IDR_MAINFRAME (English (U.S.))]
Type=1
Class=CMainFrame
CommandCount=0

[ACL:IDR_MAINFRAME (English (U.S.))]
Type=1
Class=?
Command1=IDT_TOEND
Command2=IDT_STOP
Command3=IDT_PAUSE
Command4=IDT_SLOWPLAY
Command5=IDT_REVERSE
Command6=IDT_FORWARD
Command7=IDT_PLAY
Command8=ID_FILE_OPEN
Command9=ID_FILE_SAVE
Command10=IDT_SLOWBACK
Command11=ID_NEXT_PANE
Command12=ID_PREV_PANE
Command13=ID_FILE_PROPERTIES
Command14=IDT_REWIND
Command15=IDT_TOSTART
CommandCount=15

[DLG:IDD_ABOUTBOX (English (U.S.))]
Type=1
Class=CAboutDlg
ControlCount=11
Control1=IDOK,button,1342373889
Control2=IDC_STATIC_URL1,static,1342177280
Control3=IDC_STATIC_URL2,static,1342177280
Control4=IDC_STATIC_URL3,static,1342177280
Control5=IDC_STATIC,static,1342177283
Control6=IDC_STATIC,static,1342308480
Control7=IDC_STATIC,static,1342308352
Control8=IDC_STATIC,static,1342308352
Control9=IDC_STATIC,button,1342177287
Control10=IDC_STATIC,static,1342308352
Control11=IDC_STATIC,static,1342308352

[DLG:IDD_PROPERTIES]
Type=1
Class=CProperties
ControlCount=9
Control1=IDOK,button,1342242817
Control2=IDC_STATIC,button,1342177287
Control3=IDC_NICK,static,1342308352
Control4=IDC_USERHOST,static,1342308352
Control5=IDC_STATIC,button,1342177287
Control6=IDC_SERVERADDRESS,static,1342308352
Control7=IDC_FPS,static,1342308352
Control8=IDC_STATIC,button,1342177287
Control9=IDC_RECDATE,static,1342308352

[CLS:CProperties]
Type=0
HeaderFile=Properties.h
ImplementationFile=Properties.cpp
BaseClass=CDialog
Filter=D
LastObject=CProperties
VirtualFilter=dWC

[DLG:IDD_SLIDERBAR (English (U.S.))]
Type=1
Class=CSliderBar
ControlCount=0

[CLS:CSliderBar]
Type=0
HeaderFile=SliderBar.h
ImplementationFile=SliderBar.cpp
BaseClass=CDialogBar
Filter=D
LastObject=CSliderBar
VirtualFilter=dWC

