#define WIN32_LEAN_AND_MEAN
#define _WIN32_IE 0x0500
#include <windows.h>
#include <commctrl.h>
#include <richedit.h>
#include "StackFunc.h"
#include "StrFunc.h"
#include "WideFunc.h"
#include "MethodFunc.h"
#include "IconMenu.h"
#include "AkelEdit.h"
#include "AkelDLL.h"
#include "Resources\Resource.h"


/*
//Include stack functions
#define StackGetElement
#define StackInsertAfter
#define StackInsertBefore
#define StackInsertIndex
#define StackMoveBefore
#define StackDelete
#define StackClear
#define StackSize
#include "StackFunc.h"

//Include string functions
#define WideCharLower
#define xmemcpy
#define xmemset
#define xmemcmp
#define xstrcmpW
#define xstrcmpiW
#define xstrcmpnW
#define xstrlenW
#define xstrcpyW
#define xstrcpynW
#define xatoiW
#define xitoaA
#define xitoaW
#define xuitoaW
#define dec2hexW
#define hex2decW
#define xprintfW
#define xstrstrW
#include "StrFunc.h"

//Include wide functions
#define CallWindowProcWide
#define CreateDialogWide
#define CreateProcessWide
#define CreateWindowExWide
#define DefWindowProcWide
#define DispatchMessageWide
#define ExpandEnvironmentStringsWide
#define ExtractIconExWide
#define GetMenuStringWide
#define GetMessageWide
#define GetWindowLongPtrWide
#define GetWindowTextWide
#define IconExtractWide
#define InsertMenuWide
#define IsDialogMessageWide
#define LoadImageWide
#define LoadLibraryExWide
#define RegisterClassWide
#define SearchPathWide
#define SetDlgItemTextWide
#define SetWindowLongPtrWide
#define SetWindowTextWide
#define TranslateAcceleratorWide
#define UnregisterClassWide
#include "WideFunc.h"
//*/

//Include method functions
#define ALLMETHODFUNC
#include "MethodFunc.h"

//Include icon menu functions
#define ICONMENU_INCLUDE
#include "IconMenu.h"

//Defines
#define DLLA_TOOLBAR_ROWS      1

#define STRID_SETUP                           1
#define STRID_AUTOLOAD                        2
#define STRID_BIGICONS                        3
#define STRID_FLATBUTTONS                     4
#define STRID_16BIT                           5
#define STRID_32BIT                           6
#define STRID_SIDE                            7
#define STRID_ROWS                            8
#define STRID_PARSEMSG_UNKNOWNSPECIAL         9
#define STRID_PARSEMSG_UNKNOWNMETHOD          10
#define STRID_PARSEMSG_METHODALREADYDEFINED   11
#define STRID_PARSEMSG_NOMETHOD               12
#define STRID_PARSEMSG_WRONGPARAMCOUNT        13
#define STRID_PARSEMSG_NOOPENSET              14
#define STRID_PARSEMSG_NOCOMMA                15
#define STRID_PARSEMSG_NOCLOSEPARENTHESIS     16
#define STRID_PARSEMSG_NOEOL                  17
#define STRID_IF_NOCOMMA                      18
#define STRID_IF_NOCLOSEPARENTHESIS           19
#define STRID_IF_UNKNOWNOPERATOR              20
#define STRID_IF_UNKNOWNMETHOD                21
#define STRID_IF_CALLERROR                    22
#define STRID_IF_NOFALSE                      23
#define STRID_IF_FOCUSCHANGED                 24
#define STRID_IF_WRONGPARAMCOUNT              25
#define STRID_IF_SCRIPTDENIED                 26
#define STRID_PLUGIN                          27
#define STRID_OK                              28
#define STRID_CANCEL                          29
#define STRID_DEFAULTMENU                     30

#define AKDLL_RECREATE        (WM_USER + 100)
#define AKDLL_REFRESH         (WM_USER + 101)

#ifndef WM_CLIPBOARDUPDATE
  #define WM_CLIPBOARDUPDATE  0x031D
#endif
#define AKDLL_SETUP           (WM_USER + 102)
#define AKDLL_SELTEXT         (WM_USER + 103)

#define OF_LISTTEXT       0x1
#define OF_SETTINGS       0x2
#define OF_RECT           0x4

#define EXTACT_COMMAND    1
#define EXTACT_CALL       2
#define EXTACT_EXEC       3
#define EXTACT_OPENFILE   4
#define EXTACT_SAVEFILE   5
#define EXTACT_FONT       6
#define EXTACT_RECODE     7
#define EXTACT_INSERT     8
#define EXTACT_MENU       9

#define EXTPARAM_CHAR     1
#define EXTPARAM_INT      2

#define FS_NONE            0
#define FS_FONTNORMAL      1
#define FS_FONTBOLD        2
#define FS_FONTITALIC      3
#define FS_FONTBOLDITALIC  4

//CreateToolbarData SET() flags
#define CCMS_NOSDI       0x01
#define CCMS_NOMDI       0x02
#define CCMS_NOPMDI      0x04
#define CCMS_NOFILEEXIST 0x20
#define CCMS_SKIPIF      0x40
#define CCMS_CHECKIF     0x80

#define MAX_TOOLBARTEXT_SIZE  64000

//Toolbar side
#define TBSIDE_LEFT    1
#define TBSIDE_RIGHT   2
#define TBSIDE_TOP     3
#define TBSIDE_BOTTOM  4

//Toolbar side priority
#define TSP_TOPBOTTOM  1
#define TSP_LEFTRIGHT  2

//Icon arrow overlay
#define IAO_WHOLEDROPDOWN   -1 //BTNS_WHOLEDROPDOWN style used.
#define IAO_NONE             0 //Don't draw any arrows.
#define IAO_COPYNORMAL       1 //IDI_ICONARROW1 icon used.
#define IAO_COPYWHITEASMASK  2 //IDI_ICONARROW2 icon used.

//Icon size
#define BIS_ICON16          0 //32x32 icons.
#define BIS_ICON32          1 //48x48 icons.
#define BIS_ICON24          2 //40x40 icons.

//Inactive icon modes (GrayedIcons in toolbar.ini)
#define GI_LEGACY           0 //Keep the original Windows greyed appearance.
#define GI_NORMAL           1 //Inactive icons retain their original appearance.
#define GI_OUTLINE          2 //Inactive icons become light-grey outlines.
#define GI_INK              3 //As 2, but each icon's own main (darkest) colour is treated as black. For icons drawn in one colour, e.g. blue.

//Inactive outline rendering (GrayedIcons=2).
//Dark outlines are retained; solid-colour shapes receive an outline at their silhouette.
#define INACTIVE_GRAY         220 //Default grey level (0-255) of the inactive icon lines. Can be changed per toolbar with InactiveGray=n in the toolbar ini file.
#define INACTIVE_CHROMA_LOW   20  //Colourfulness (max-min of RGB) at or below this is treated as black/grey.
#define INACTIVE_CHROMA_HIGH  60  //Colourfulness at or above this is removed completely.
#define INACTIVE_DARK_FLOOR   60  //Darkness (0-255) below this is removed (pale tones vanish).
#define INACTIVE_GROW         0   //Outline thickness. 0 = same as the normal icon, 1 = one pixel wider on each side.
#define INACTIVE_SCALE        100  //Inactive icon size in percent of the normal icon (100 = same size). Applied after the outline is built.
#define INACTIVE_GAIN         120 //Line strength in percent (100 = as is, higher = bolder).

#define IMENU_EDIT     0x00000001
#define IMENU_CHECKS   0x00000004

//If() method states
#define IFS_NORMAL           0x0
#define IFS_CHECKED          0x1
#define IFS_GRAYED           0x2
#define IFS_DISABLED         0x4 //Only for ContextMenu

//AKD_IFEXPRESSION custom errors
#define IEE_FOCUSCHANGED     7

#define TOOLBARBACKGROUNDA   "ToolbarBG"
#define TOOLBARBACKGROUNDW  L"ToolbarBG"

//SEPARATOR2: blank space with a vertical bar in the centre (added)
//Syntax: SEPARATOR2(fraction, thickness), e.g. SEPARATOR2(1/2, 3). Both parameters are optional.
//  fraction  - space width as a fraction of the icon width (1/2, 1/3, 1/1, ...)
//  thickness - bar thickness in pixels
#define SEPARATOR2_ID             0xE002  //Unique command ID, must not clash with button IDs (1, 2, 3...)
#define SEPARATOR2_DEFAULT_NUM    1       //Default fraction numerator
#define SEPARATOR2_DEFAULT_DEN    2       //Default fraction denominator
#define SEPARATOR2_THICK_LARGE    4       //Default bar thickness for large and medium icons (48, 40)
#define SEPARATOR2_THICK_SMALL    3       //Default bar thickness for small icons (32)
#define SEPARATOR2_MAX_FRACTION   20      //Largest accepted numerator or denominator
#define SEPARATOR2_MAX_THICKNESS  1000    //Largest accepted thickness
#define SEPARATOR2_COLOR          RGB(64, 64, 64)  //Bar colour (dark grey)
#ifndef TBIF_BYINDEX
  #define TBIF_BYINDEX  0x80000000
#endif

//Small toolbar at the top of the setup dialog (added)
#define DLGBAR_FIRST_ID    0xE100  //Must not clash with IDOK, IDCANCEL or other dialog IDs
#define DLGBAR_COMMAND     1       //Internal AkelPad command (nCommand)
#define DLGBAR_SCRIPT      2       //Script run by the Scripts plugin (wpText = script file name)
#define DLGBAR_EXEC        3       //External program (wpText = command line)
#define DLGBAR_SELECTALL   4       //Select all text in the dialog edit box
#define DLGBAR_MAX         8       //Largest number of user items
#define DLGBAR_LABEL_SIZE  32
#define DLGBAR_EDIT_ID     (DLGBAR_FIRST_ID + DLGBAR_MAX)  //"Edit..." button
#define DLGBAR_NAME_CTL    200     //Editor controls: 200..207 names
#define DLGBAR_CMD_CTL     300     //Editor controls: 300..307 commands
#define OF_DLGBAR          0x8

#define ROWSHOW_UNCHANGE -2
#define ROWSHOW_INVERT   -1
#define ROWSHOW_OFF       0
#define ROWSHOW_ON        1

#ifndef BTNS_WHOLEDROPDOWN
  #define BTNS_WHOLEDROPDOWN 0x0080
#endif
#ifndef TBSTYLE_EX_DOUBLEBUFFER
  #define TBSTYLE_EX_DOUBLEBUFFER 0x00000080
#endif

typedef struct _STATEIF {
  struct _STATEIF *next;
  struct _STATEIF *prev;
  DWORD dwFlags;
  STACKEXTPARAM hParamStack;
  INT_PTR nValue;
  BOOL bCalculated;
  int nStopError;
} STATEIF;

typedef struct {
  STATEIF *first;
  STATEIF *last;
} STACKSTATEIF;

typedef struct _TOOLBARITEM {
  struct _TOOLBARITEM *next;
  struct _TOOLBARITEM *prev;
  BOOL bUpdateItem;
  BOOL bGrayed; //Logical inactive state, used when GrayedIcons=0 (button is never disabled in the control).
  STATEIF *lpStateIf;
  BOOL bAutoLoad;
  DWORD dwAction;
  int nTextOffset;
  TBBUTTON tbb;
  int nButtonWidth;
  wchar_t wszButtonItem[MAX_PATH];
  STACKEXTPARAM hParamStack;
  STACKEXTPARAM hParamMenuName;
} TOOLBARITEM;

typedef struct {
  TOOLBARITEM *first;
  TOOLBARITEM *last;
  HIMAGELIST hImageList;
  HIMAGELIST hDisabledImageList;
  int nRows;
  int nSepRows;
  STACKSTATEIF hStateIfStack;
} STACKTOOLBAR;

typedef struct _ROWITEM {
  struct _ROWITEM *next;
  struct _ROWITEM *prev;
  int nRow;
  TOOLBARITEM *lpFirstToolbarItem;
} ROWITEM;

typedef struct {
  ROWITEM *first;
  ROWITEM *last;
  int nElements;
} STACKROW;

//ContextMenu::Show external call
typedef struct {
  UINT_PTR dwStructSize;
  INT_PTR nAction;
  unsigned char *pPosX;
  unsigned char *pPosY;
  INT_PTR nMenuIndex;
  unsigned char *pMenuName;
  INT_PTR *lpnMenuHeight;
} DLLEXTCONTEXTMENU;

#define DLLA_CONTEXTMENU_SHOWSUBMENU   1

//Setup dialog toolbar item (added)
typedef struct {
  wchar_t wszLabel[DLGBAR_LABEL_SIZE];
  wchar_t wszCommand[MAX_PATH];
} DLGBARITEM;

//Functions prototypes
HWND CreateDlgBar(HWND hDlg, HWND hWndBelow);
void FillDlgBar(HWND hWndBar);
void CallDlgBar(HWND hDlg, int nIndex);
void EditDlgBar(HWND hDlg);
HWND CreateDlgBarControl(HWND hDlg, const wchar_t *wpClass, const wchar_t *wpText, DWORD dwStyle, int x, int y, int cx, int cy, int nID, HFONT hFont);
BOOL CALLBACK DlgBarEditProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK MainDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK NewEditDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
DWORD WINAPI ThreadProc(LPVOID lpParameter);
LRESULT CALLBACK NewMainProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
void CALLBACK NewMainProcRet(CWPRETSTRUCT *cwprs);
LRESULT CALLBACK ToolbarBGProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK NewToolbarProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
VOID CALLBACK PaintTimerProc(HWND hwnd, UINT uMsg, UINT_PTR idEvent, DWORD dwTime);

BOOL CreateToolbarWindow();
BOOL CreateToolbarData(STACKTOOLBAR *hStack, const wchar_t *wpText);
DWORD IsFlagOn(DWORD dwSetFlags, DWORD dwCheckFlags);
int ParseRows(STACKROW *lpRowListStack);
ROWITEM* GetRow(STACKROW *lpRowListStack, int nRow);
TOOLBARITEM* GetFirstToolbarItemOfNextRow(ROWITEM *lpRowItem);
void FreeRows(STACKROW *lpRowListStack);
HICON CreateInactiveIcon(HICON hIcon, BOOL bInkMode);
int InkNormalize(int nValue, int nInk);
void SetButtonGrayed(TOOLBARITEM *lpButton, DWORD dwButtonState, BOOL bGrayed);
BOOL ClipboardHasText();
void FreeToolbarData(STACKTOOLBAR *hStack);
void SetToolbarButtons(STACKTOOLBAR *hStack);
void ClearToolbarButtons();
void UpdateToolbar(STACKTOOLBAR *hStack);
void ViewItemCode(TOOLBARITEM *lpButton);
void CallToolbar(STACKTOOLBAR *hStack, int nItem);
void CallContextMenuShow(TOOLBARITEM *lpButton, int nPosX, int nPosY, INT_PTR *lpnMenuHeight);
int GetMenuPosY(TOOLBARITEM *lpButton, RECT *rcButton);
void DestroyToolbarWindow(BOOL bDestroyBG);
TOOLBARITEM* StackInsertBeforeButton(STACKTOOLBAR *hStack, TOOLBARITEM *lpInsertBefore);
TOOLBARITEM* StackGetButtonByID(STACKTOOLBAR *hStack, int nItemID);
TOOLBARITEM* StackGetButtonByIndex(STACKTOOLBAR *hStack, int nIndex);
void StackFreeButton(STACKTOOLBAR *hStack);

int GetWord(const wchar_t *wpText, wchar_t *wszWord, int nWordMax, const wchar_t **wppNextWord, BOOL *lpbQuote);
BOOL NextLine(const wchar_t **wpText);
BOOL SkipComment(const wchar_t **wpText);
int GetFileDir(const wchar_t *wpFile, int nFileLen, wchar_t *wszFileDir, int nFileDirMax);
INT_PTR TranslateEscapeString(HWND hWndEdit, const wchar_t *wpInput, wchar_t *wszOutput, DWORD *lpdwCaret);
int TranslateFileString(const wchar_t *wpString, wchar_t *wszBuffer, int nBufferSize);

int GetCurFile(wchar_t *wszFile, int nMaxFile);
INT_PTR GetEditText(HWND hWnd, wchar_t **wpText);
INT_PTR CopyWideStr(const wchar_t *wpSrc, INT_PTR nSrcLen, wchar_t **wppDst);
BOOL FreeWideStr(wchar_t **wppWideStr);
void ShowStandardEditMenu(HWND hWnd, HMENU hMenu, BOOL bMouse);
DWORD ScrollCaret(HWND hWnd);

void ReadOptions(DWORD dwFlags);
void ParseInactiveColor(const wchar_t *wpValue);
void SaveOptions(DWORD dwFlags);
wchar_t* GetDefaultMenu(int nStringID);
const char* GetLangStringA(LANGID wLangID, int nStringID);
const wchar_t* GetLangStringW(LANGID wLangID, int nStringID);
BOOL IsExtCallParamValid(LPARAM lParam, int nIndex);
INT_PTR GetExtCallParam(LPARAM lParam, int nIndex);
BOOL SetExtCallParam(LPARAM lParam, int nIndex, INT_PTR nData);
void InitCommon(PLUGINDATA *pd);
void InitMain();
void UninitMain();

//Global variables
char szBuffer[BUFFER_SIZE];
wchar_t wszBuffer[BUFFER_SIZE];
wchar_t wszPluginName[MAX_PATH];
wchar_t wszPluginTitle[MAX_PATH];
HANDLE hHeap;
HINSTANCE hInstanceEXE;
HINSTANCE hInstanceDLL;
HWND hMainWnd;
HWND hMdiClient;
HMENU hMainMenu;
HMENU hMenuRecentFiles;
HMENU hPopupEdit;
HICON hMainIcon;
HACCEL hGlobalAccel;
BOOL bOldWindows;
BOOL bNewComctl32;
int nMDI;
LANGID wLangModule;
BOOL bInitCommon=FALSE;
BOOL bInitMain=FALSE;
DWORD dwSaveFlags=0;
char szExeDir[MAX_PATH];
wchar_t wszExeDir[MAX_PATH];
char *szToolBarText=NULL;
wchar_t *wszToolBarText=NULL;
STACKTOOLBAR hStackToolbar={0};
wchar_t wszRowList[MAX_PATH]=L"";
STACKROW hRowListStack={0};
HWND hToolbarBG=NULL;
HWND hToolbar=NULL;
HICON hIconArrowOverlay=NULL;
int nArrowOverlay=IAO_COPYWHITEASMASK;
int nBigIcons=BIS_ICON16;
BOOL bFlatButtons=TRUE;
int nIconsBit=32;
int nGrayedIcons=GI_LEGACY;
int nInactiveGray=INACTIVE_GRAY; //Legacy single grey level. Kept so InactiveGray=n still works and as the default.
int nInactiveR=INACTIVE_GRAY;    //Inactive icon colour channels, from InactiveIcons=R,G,B in the ini file.
int nInactiveG=INACTIVE_GRAY;
int nInactiveB=INACTIVE_GRAY;
int nToolbarSide=TBSIDE_TOP;
int nSidePriority=TSP_TOPBOTTOM;
SIZE sizeToolbar={0};
SIZE sizeButtons={0};
SIZE sizeIcon={0};
CHARRANGE64 crExtSetSel={0};
UINT_PTR dwPaintTimerId=0;
BOOL bLockRefresh=FALSE;
HWND hWndMainDlg=NULL;
RECT rcMainMinMaxDialog={532, 174, 0, 0};
RECT rcMainCurrentDialog={0};
int nFocusChanged=0;
WNDPROC lpOldToolbarProc=NULL;
WNDPROC lpOldEditDlgProc=NULL;
WNDPROCDATA *NewMainProcData=NULL;
WNDPROCRETDATA *NewMainProcRetData=NULL;
WNDPROCRETDATA *NewFrameProcRetData=NULL;


//Setup dialog toolbar items: defaults until the user saves their own (added)
DLGBARITEM DlgBarItems[DLGBAR_MAX]={
  {L"Select All",   L"SelectAll"},
  {L"Find/Replace", L"\"C:\\Program Files (x86)\\AutoIt3\\Scripts\\Claude_FindReplace4_x64.exe\""},
  {L"Find",         L"\"C:\\Program Files (x86)\\AutoIt3\\Scripts\\DS_PhraseSearch.exe\""}
};

//Identification
void __declspec(dllexport) DllAkelPadID(PLUGINVERSION *pv)
{
  pv->dwAkelDllVersion=AKELDLL;
  pv->dwExeMinVersion3x=MAKE_IDENTIFIER(-1, -1, -1, -1);
  pv->dwExeMinVersion4x=MAKE_IDENTIFIER(4, 9, 7, 0);
  pv->pPluginName="ToolBar";
}

//Plugin extern function
void __declspec(dllexport) Main(PLUGINDATA *pd)
{
  pd->dwSupport|=PDS_SUPPORTALL;
  if (pd->dwSupport & PDS_GETSUPPORT)
    return;

  if (!bInitCommon) InitCommon(pd);

  if (pd->lParam)
  {
    INT_PTR nAction=GetExtCallParam(pd->lParam, 1);

    if (nAction == DLLA_TOOLBAR_ROWS)
    {
      unsigned char *pRows=NULL;
      wchar_t *wpRows;
      int nCompare;

      if (IsExtCallParamValid(pd->lParam, 2))
        pRows=(unsigned char *)GetExtCallParam(pd->lParam, 2);

      if (pRows)
      {
        if (pd->dwSupport & PDS_STRANSI)
          wpRows=AllocWide((char *)pRows);
        else
          wpRows=(wchar_t *)pRows;
        nCompare=xstrcmpW(wpRows, wszRowList);
        xstrcpynW(wszRowList, wpRows, MAX_PATH);
        if (pd->dwSupport & PDS_STRANSI)
          FreeWide(wpRows);

        if (nCompare)
        {
          dwSaveFlags|=OF_SETTINGS;

          if (bInitMain)
          {
            PostMessage(hToolbarBG, AKDLL_RECREATE, 0, 0);

            //If plugin already loaded, stay in memory and don't change active status
            if (pd->bInMemory) pd->nUnload=UD_NONUNLOAD_UNCHANGE;
            return;
          }
        }
      }
    }
  }

  //Is plugin already loaded?
  if (bInitMain)
  {
    UninitMain();

    SendMessage(hMainWnd, AKD_RESIZE, 0, 0);
  }
  else
  {
    InitMain();

    if (!pd->bOnStart)
    {
      CreateToolbarWindow();
      SendMessage(hMainWnd, AKD_RESIZE, 0, 0);
    }

    //Stay in memory, and show as active
    pd->nUnload=UD_NONUNLOAD_ACTIVE;
  }
}

BOOL CALLBACK MainDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  static HWND hWndToolBarText;
  static HWND hWndBigIconsCheck;
  static HWND hWndFlatButtonsCheck;
  static HWND hWndBit16;
  static HWND hWndBit32;
  static HWND hWndSideLeft;
  static HWND hWndSideTop;
  static HWND hWndSideRight;
  static HWND hWndSideBottom;
  static HWND hWndSideLabel;
  static HWND hWndRowsLabel;
  static HWND hWndRowsEdit;
  static HWND hWndOK;
  static HWND hWndCancel;
  static HWND hWndDlgBar;
  static RESIZEDIALOG rds[]={{&hWndToolBarText,      RDS_SIZE|RDS_X, 0},
                             {&hWndToolBarText,      RDS_SIZE|RDS_Y, 0},
                             {&hWndBigIconsCheck,    RDS_MOVE|RDS_Y, 0},
                             {&hWndFlatButtonsCheck, RDS_MOVE|RDS_Y, 0},
                             {&hWndBit16,            RDS_MOVE|RDS_Y, 0},
                             {&hWndBit32,            RDS_MOVE|RDS_Y, 0},
                             {&hWndSideLeft,         RDS_MOVE|RDS_Y, 0},
                             {&hWndSideTop,          RDS_MOVE|RDS_Y, 0},
                             {&hWndSideRight,        RDS_MOVE|RDS_Y, 0},
                             {&hWndSideBottom,       RDS_MOVE|RDS_Y, 0},
                             {&hWndSideLabel,        RDS_MOVE|RDS_Y, 0},
                             {&hWndRowsLabel,        RDS_MOVE|RDS_Y, 0},
                             {&hWndRowsEdit,         RDS_MOVE|RDS_Y, 0},
                             {&hWndOK,               RDS_MOVE|RDS_X, 0},
                             {&hWndOK,               RDS_MOVE|RDS_Y, 0},
                             {&hWndCancel,           RDS_MOVE|RDS_X, 0},
                             {&hWndCancel,           RDS_MOVE|RDS_Y, 0},
                             {0, 0, 0}};

  if (uMsg == WM_INITDIALOG)
  {
    SendMessage(hDlg, WM_SETICON, (WPARAM)ICON_BIG, (LPARAM)hMainIcon);
    hWndToolBarText=GetDlgItem(hDlg, IDC_TOOLBARTEXT);
    hWndBigIconsCheck=GetDlgItem(hDlg, IDC_BIGICONS);
    hWndFlatButtonsCheck=GetDlgItem(hDlg, IDC_FLATBUTTONS);
    hWndBit16=GetDlgItem(hDlg, IDC_16BIT);
    hWndBit32=GetDlgItem(hDlg, IDC_32BIT);
    hWndSideLeft=GetDlgItem(hDlg, IDC_SIDELEFT);
    hWndSideTop=GetDlgItem(hDlg, IDC_SIDETOP);
    hWndSideRight=GetDlgItem(hDlg, IDC_SIDERIGHT);
    hWndSideBottom=GetDlgItem(hDlg, IDC_SIDEBOTTOM);
    hWndSideLabel=GetDlgItem(hDlg, IDC_SIDE_LABEL);
    hWndRowsLabel=GetDlgItem(hDlg, IDC_ROWS_LABEL);
    hWndRowsEdit=GetDlgItem(hDlg, IDC_ROWS);
    hWndOK=GetDlgItem(hDlg, IDOK);
    hWndCancel=GetDlgItem(hDlg, IDCANCEL);

    SetWindowTextWide(hDlg, wszPluginTitle);
    SetDlgItemTextWide(hDlg, IDC_BIGICONS, GetLangStringW(wLangModule, STRID_BIGICONS));
    SetDlgItemTextWide(hDlg, IDC_FLATBUTTONS, GetLangStringW(wLangModule, STRID_FLATBUTTONS));
    SetDlgItemTextWide(hDlg, IDC_16BIT, GetLangStringW(wLangModule, STRID_16BIT));
    SetDlgItemTextWide(hDlg, IDC_32BIT, GetLangStringW(wLangModule, STRID_32BIT));
    SetDlgItemTextWide(hDlg, IDC_SIDE_LABEL, GetLangStringW(wLangModule, STRID_SIDE));
    SetDlgItemTextWide(hDlg, IDC_ROWS_LABEL, GetLangStringW(wLangModule, STRID_ROWS));
    SetDlgItemTextWide(hDlg, IDOK, GetLangStringW(wLangModule, STRID_OK));
    SetDlgItemTextWide(hDlg, IDCANCEL, GetLangStringW(wLangModule, STRID_CANCEL));

    SendMessage(hWndToolBarText, AEM_SETEVENTMASK, 0, AENM_SELCHANGE|AENM_TEXTCHANGE|AENM_TEXTINSERT|AENM_TEXTDELETE|AENM_POINT);
    SendMessage(hWndToolBarText, EM_SETEVENTMASK, 0, ENM_SELCHANGE|ENM_CHANGE);
    SendMessage(hWndToolBarText, EM_EXLIMITTEXT, 0, MAX_TOOLBARTEXT_SIZE);
    SetWindowTextWide(hWndToolBarText, wszToolBarText);

    if (nBigIcons == BIS_ICON32)
      SendMessage(hWndBigIconsCheck, BM_SETCHECK, BST_CHECKED, 0);
    else if (nBigIcons == BIS_ICON24)
      SendMessage(hWndBigIconsCheck, BM_SETCHECK, BST_INDETERMINATE, 0);
    if (bFlatButtons)
      SendMessage(hWndFlatButtonsCheck, BM_SETCHECK, BST_CHECKED, 0);
    if (nIconsBit == 16)
      SendMessage(hWndBit16, BM_SETCHECK, BST_CHECKED, 0);
    else
      SendMessage(hWndBit32, BM_SETCHECK, BST_CHECKED, 0);

    if (nToolbarSide == TBSIDE_LEFT)
      SendMessage(hWndSideLeft, BM_SETCHECK, BST_CHECKED, 0);
    else if (nToolbarSide == TBSIDE_TOP)
      SendMessage(hWndSideTop, BM_SETCHECK, BST_CHECKED, 0);
    else if (nToolbarSide == TBSIDE_RIGHT)
      SendMessage(hWndSideRight, BM_SETCHECK, BST_CHECKED, 0);
    else if (nToolbarSide == TBSIDE_BOTTOM)
      SendMessage(hWndSideBottom, BM_SETCHECK, BST_CHECKED, 0);

    SetWindowTextWide(hWndRowsEdit, wszRowList);

    //Added. Must stay before AKD_RESIZEDIALOG (end of this function) so it sees the new edit position.
    hWndDlgBar=CreateDlgBar(hDlg, hWndToolBarText);

    lpOldEditDlgProc=(WNDPROC)GetWindowLongPtrWide(hWndToolBarText, GWLP_WNDPROC);
    SetWindowLongPtrWide(hWndToolBarText, GWLP_WNDPROC, (UINT_PTR)NewEditDlgProc);

    SendMessage(hMainWnd, AKD_SETMODELESS, (WPARAM)hDlg, MLA_ADD);

    //Post AKDLL_SELTEXT because dialog size can be changed after AKD_RESIZEDIALOG
    PostMessage(hDlg, AKDLL_SELTEXT, 0, 0);
  }
  else if (uMsg == AKDLL_SELTEXT)
  {
    if (IsIconic(hDlg))
      ShowWindow(hDlg, SW_RESTORE);

    if (crExtSetSel.cpMin || crExtSetSel.cpMax)
    {
      int nLine;

      if (crExtSetSel.cpMax < crExtSetSel.cpMin)
      {
        nLine=(int)SendMessage(hWndToolBarText, EM_EXLINEFROMCHAR, 0, crExtSetSel.cpMin);
        crExtSetSel.cpMax=SendMessage(hWndToolBarText, EM_LINEINDEX, nLine, 0) + SendMessage(hWndToolBarText, EM_LINELENGTH, crExtSetSel.cpMin, 0);
      }

      SendMessage(hWndToolBarText, AEM_LOCKSCROLL, SB_BOTH, TRUE);
      SendMessage(hWndToolBarText, EM_SETSEL, crExtSetSel.cpMax, crExtSetSel.cpMin);
      SendMessage(hWndToolBarText, AEM_LOCKSCROLL, SB_BOTH, FALSE);
      ScrollCaret(hWndToolBarText);

      crExtSetSel.cpMin=0;
      crExtSetSel.cpMax=0;
    }
  }
  else if (uMsg == WM_COMMAND)
  {
    if (hWndDlgBar && (HWND)lParam == hWndDlgBar)
    {
      if (LOWORD(wParam) == DLGBAR_EDIT_ID)
      {
        EditDlgBar(hDlg);
        FillDlgBar(hWndDlgBar);
      }
      else CallDlgBar(hDlg, LOWORD(wParam) - DLGBAR_FIRST_ID);
      return TRUE;
    }
    if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
    {
      BOOL bUpdate=FALSE;

      if (LOWORD(wParam) == IDOK)
      {
        STACKTOOLBAR hTestStack;
        wchar_t *wszTest;
        int nValue;

        //Big icons
        if (SendMessage(hWndBigIconsCheck, BM_GETCHECK, 0, 0) == BST_CHECKED)
          nValue=BIS_ICON32;
        else if (SendMessage(hWndBigIconsCheck, BM_