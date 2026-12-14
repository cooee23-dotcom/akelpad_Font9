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
#define INACTIVE_GRAY         220 //Default colour of the inactive icon lines is this grey (R=G=B). Used when the toolbar ini file has no InactiveColor=R,G,B (or InactiveGray=n).
#define INACTIVE_R            INACTIVE_GRAY //Default red   (0-255).
#define INACTIVE_G            INACTIVE_GRAY //Default green (0-255).
#define INACTIVE_B            INACTIVE_GRAY //Default blue  (0-255).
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
BOOL ParseInactiveColor(const wchar_t *wpText, int *lpR, int *lpG, int *lpB);
void ApplyInactiveColor();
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
int nInactiveR=INACTIVE_R; //Colour used for inactive icons. Start at the defaults embedded in the DLL
int nInactiveG=INACTIVE_G; //and are replaced by InactiveColor=R,G,B (or InactiveGray=n) from the ini file.
int nInactiveB=INACTIVE_B;
int nInactiveGray=-1;      //InactiveGray=n from the ini file (-1 = not set).
wchar_t wszInactiveColor[32]=L""; //InactiveColor=R,G,B text from the ini file (empty = not set).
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
        else if (SendMessage(hWndBigIconsCheck, BM_GETCHECK, 0, 0) == BST_INDETERMINATE)
          nValue=BIS_ICON24;
        else
          nValue=BIS_ICON16;
        if (nValue != nBigIcons)
        {
          nBigIcons=nValue;
          bUpdate=TRUE;
        }

        //Flat buttons
        if (SendMessage(hWndFlatButtonsCheck, BM_GETCHECK, 0, 0) != bFlatButtons)
        {
          bFlatButtons=!bFlatButtons;

          nValue=(int)SendMessage(hToolbar, TB_GETSTYLE, 0, 0);
          if (bFlatButtons)
            SendMessage(hToolbar, TB_SETSTYLE, 0, nValue | TBSTYLE_FLAT);
          else
            SendMessage(hToolbar, TB_SETSTYLE, 0, nValue & ~TBSTYLE_FLAT);

          InvalidateRect(hToolbar, NULL, TRUE);
        }

        //Icons bit
        if (SendMessage(hWndBit16, BM_GETCHECK, 0, 0) == BST_CHECKED)
          nValue=16;
        else
          nValue=32;
        if (nIconsBit != nValue)
        {
          nIconsBit=nValue;
          bUpdate=TRUE;
        }

        //Toolbar side
        if (SendMessage(hWndSideLeft, BM_GETCHECK, 0, 0) == BST_CHECKED)
          nValue=TBSIDE_LEFT;
        else if (SendMessage(hWndSideTop, BM_GETCHECK, 0, 0) == BST_CHECKED)
          nValue=TBSIDE_TOP;
        else if (SendMessage(hWndSideRight, BM_GETCHECK, 0, 0) == BST_CHECKED)
          nValue=TBSIDE_RIGHT;
        else if (SendMessage(hWndSideBottom, BM_GETCHECK, 0, 0) == BST_CHECKED)
          nValue=TBSIDE_BOTTOM;
        if (nToolbarSide != nValue)
        {
          nToolbarSide=nValue;
          bUpdate=TRUE;
        }

        if (SendMessage(hWndRowsEdit, EM_GETMODIFY, 0, 0))
        {
          GetWindowTextWide(hWndRowsEdit, wszRowList, MAX_PATH);
          bUpdate=TRUE;
        }

        if (SendMessage(hWndToolBarText, EM_GETMODIFY, 0, 0))
        {
          GetEditText(hWndToolBarText, &wszTest);

          //Test for errors
          xmemset(&hTestStack, 0, sizeof(STACKTOOLBAR));

          if (!CreateToolbarData(&hTestStack, wszTest))
          {
            FreeToolbarData(&hTestStack);
            FreeWideStr(&wszTest);
            return FALSE;
          }

          //Success
          FreeToolbarData(&hStackToolbar);
          FreeWideStr(&wszToolBarText);
          wszToolBarText=wszTest;
          xmemcpy(&hStackToolbar, &hTestStack, sizeof(STACKTOOLBAR));

          if (!*wszToolBarText)
          {
            FreeToolbarData(&hStackToolbar);
            FreeWideStr(&wszToolBarText);
            wszToolBarText=GetDefaultMenu(STRID_DEFAULTMENU);
            CreateToolbarData(&hStackToolbar, wszToolBarText);
          }
          bUpdate=TRUE;
        }
        dwSaveFlags|=OF_LISTTEXT|OF_SETTINGS;
      }
      if (dwSaveFlags)
      {
        SaveOptions(dwSaveFlags);
        dwSaveFlags=0;
      }

      SendMessage(hMainWnd, AKD_SETMODELESS, (WPARAM)hDlg, MLA_DELETE);
      DestroyWindow(hWndMainDlg);
      hWndMainDlg=NULL;
      if (bUpdate)
        PostMessage(hToolbarBG, AKDLL_RECREATE, 0, 0);
    }
  }
  else if (uMsg == WM_CLOSE)
  {
    PostMessage(hDlg, WM_COMMAND, IDCANCEL, 0);
    return TRUE;
  }

  //Dialog resize messages
  {
    RESIZEDIALOGMSG rdsm={&rds[0], &rcMainMinMaxDialog, &rcMainCurrentDialog, RDM_PAINTSIZEGRIP, hDlg, uMsg, wParam, lParam};

    if (SendMessage(hMainWnd, AKD_RESIZEDIALOG, 0, (LPARAM)&rdsm))
      dwSaveFlags|=OF_RECT;
  }

  return FALSE;
}

//Added: (re)build the buttons. "Edit..." comes first so it is never cut off.
void FillDlgBar(HWND hWndBar)
{
  TBBUTTON tbb[DLGBAR_MAX + 1];
  int nCount=1;
  int i;

  while (SendMessage(hWndBar, TB_DELETEBUTTON, 0, 0));

  xmemset(tbb, 0, sizeof(tbb));
  tbb[0].idCommand=DLGBAR_EDIT_ID;
  tbb[0].iString=(INT_PTR)L"Edit...";

  for (i=0; i < DLGBAR_MAX; ++i)
  {
    if (*DlgBarItems[i].wszLabel && *DlgBarItems[i].wszCommand)
    {
      tbb[nCount].idCommand=DLGBAR_FIRST_ID + i;
      tbb[nCount].iString=(INT_PTR)DlgBarItems[i].wszLabel;
      ++nCount;
    }
  }
  for (i=0; i < nCount; ++i)
  {
    tbb[i].iBitmap=-2;  //I_IMAGENONE
    tbb[i].fsState=TBSTATE_ENABLED;
    tbb[i].fsStyle=TBSTYLE_BUTTON|TBSTYLE_AUTOSIZE;
  }
  SendMessage(hWndBar, TB_ADDBUTTONSW, nCount, (LPARAM)tbb);
}

//Added: create the dialog toolbar above hWndBelow and shrink that control to make room
HWND CreateDlgBar(HWND hDlg, HWND hWndBelow)
{
  HWND hWndBar;
  RECT rc;
  int nHeight;

  GetWindowRect(hWndBelow, &rc);
  MapWindowPoints(NULL, hDlg, (LPPOINT)&rc, 2);

  if (!(hWndBar=CreateWindowExWide(0, L"ToolbarWindow32", NULL,
                  WS_CHILD|WS_VISIBLE|TBSTYLE_FLAT|TBSTYLE_LIST|CCS_NOPARENTALIGN|CCS_NORESIZE|CCS_NODIVIDER,
                  0, 0, 0, 0, hDlg, NULL, hInstanceDLL, NULL)))
    return NULL;

  SendMessage(hWndBar, TB_BUTTONSTRUCTSIZE, sizeof(TBBUTTON), 0);
  SendMessage(hWndBar, WM_SETFONT, SendMessage(hDlg, WM_GETFONT, 0, 0), FALSE);
  SendMessage(hWndBar, TB_SETBITMAPSIZE, 0, MAKELONG(0, 0));

  FillDlgBar(hWndBar);

  nHeight=HIWORD(SendMessage(hWndBar, TB_GETBUTTONSIZE, 0, 0)) + 4;
  SetWindowPos(hWndBar, 0, rc.left, rc.top, rc.right - rc.left, nHeight, SWP_NOZORDER|SWP_NOACTIVATE);
  SetWindowPos(hWndBelow, 0, rc.left, rc.top + nHeight, rc.right - rc.left, rc.bottom - rc.top - nHeight, SWP_NOZORDER|SWP_NOACTIVATE);
  return hWndBar;
}

//Added: run a dialog toolbar button
void CallDlgBar(HWND hDlg, int nIndex)
{
  const wchar_t *wpCommand;
  const wchar_t *wpEnd;
  int nLen;
  int nCommand;
  BOOL bScript;

  if (nIndex < 0 || nIndex >= DLGBAR_MAX) return;
  wpCommand=DlgBarItems[nIndex].wszCommand;
  nLen=(int)xstrlenW(wpCommand);
  if (!nLen) return;
  nCommand=(int)xatoiW(wpCommand, &wpEnd);

  //A .js or .vbs name without a folder is run by the Scripts plugin
  bScript=((nLen > 3 && !xstrcmpiW(wpCommand + nLen - 3, L".js")) ||
           (nLen > 4 && !xstrcmpiW(wpCommand + nLen - 4, L".vbs")));
  for (wpEnd=wpCommand; *wpEnd; ++wpEnd)
    if (*wpEnd == L'\\') bScript=FALSE;
  for (wpEnd=wpCommand; *wpEnd >= L'0' && *wpEnd <= L'9'; ++wpEnd);

  //The find tools and Select All work on the edit box, so give it the focus
  SetFocus(GetDlgItem(hDlg, IDC_TOOLBARTEXT));

  if (!xstrcmpiW(wpCommand, L"SelectAll"))
  {
    SendDlgItemMessage(hDlg, IDC_TOOLBARTEXT, EM_SETSEL, 0, -1);
  }
  else if (!*wpEnd)
  {
    PostMessage(hMainWnd, WM_COMMAND, nCommand, 0);
  }
  else if (bScript)
  {
    //One memory block: call header, Scripts::Main parameters, script name. AkelPad frees it.
    PLUGINCALLPOSTW *pcp;
    INT_PTR *lpParams;
    wchar_t *wpName;
    int nNameSize=((int)xstrlenW(wpCommand) + 1) * sizeof(wchar_t);

    if (pcp=(PLUGINCALLPOSTW *)GlobalAlloc(GPTR, sizeof(PLUGINCALLPOSTW) + 3 * sizeof(INT_PTR) + nNameSize))
    {
      lpParams=(INT_PTR *)((unsigned char *)pcp + sizeof(PLUGINCALLPOSTW));
      wpName=(wchar_t *)(lpParams + 3);
      xmemcpy(wpName, wpCommand, nNameSize);
      lpParams[0]=3 * sizeof(INT_PTR);  //Structure size
      lpParams[1]=1;                    //Action: execute script
      lpParams[2]=(INT_PTR)wpName;
      xstrcpynW(pcp->szFunction, L"Scripts::Main", MAX_PATH);
      pcp->lParam=(LPARAM)lpParams;
      PostMessage(hMainWnd, AKD_DLLCALLW, 0, (LPARAM)pcp);
    }
  }
  else
  {
    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    wchar_t wszCmdLine[MAX_PATH];

    //CreateProcessW may modify the command line, so pass a copy
    xstrcpynW(wszCmdLine, wpCommand, MAX_PATH);
    xmemset(&si, 0, sizeof(STARTUPINFOW));
    si.cb=sizeof(STARTUPINFOW);
    if (CreateProcessWide(NULL, wszCmdLine, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi))
    {
      CloseHandle(pi.hProcess);
      CloseHandle(pi.hThread);
    }
    else MessageBoxW(hDlg, wszCmdLine, L"Could not start program", MB_OK|MB_ICONERROR);
  }
}

//Added: editor window, built in code so no .rc change is needed
void EditDlgBar(HWND hDlg)
{
  static DWORD dwTemplate[16];  //Static = starts zeroed without memset. Trailing zeros = no menu, default class, no title
  DLGTEMPLATE *lpdt=(DLGTEMPLATE *)dwTemplate;

  lpdt->style=DS_MODALFRAME|DS_CENTER|WS_POPUP|WS_CAPTION|WS_SYSMENU;
  lpdt->cx=360;
  lpdt->cy=178;
  DialogBoxIndirectParamW(hInstanceDLL, lpdt, hDlg, (DLGPROC)DlgBarEditProc, (LPARAM)SendMessage(hDlg, WM_GETFONT, 0, 0));
}

//Added: create a child control, position given in dialog units
HWND CreateDlgBarControl(HWND hDlg, const wchar_t *wpClass, const wchar_t *wpText, DWORD dwStyle, int x, int y, int cx, int cy, int nID, HFONT hFont)
{
  RECT rc;
  HWND hWnd;

  rc.left=x;
  rc.top=y;
  rc.right=x + cx;
  rc.bottom=y + cy;
  MapDialogRect(hDlg, &rc);
  hWnd=CreateWindowExWide((dwStyle & WS_BORDER)?WS_EX_CLIENTEDGE:0, wpClass, wpText, WS_CHILD|WS_VISIBLE|(dwStyle & ~WS_BORDER),
                          rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, hDlg, (HMENU)(UINT_PTR)nID, hInstanceDLL, NULL);
  SendMessage(hWnd, WM_SETFONT, (WPARAM)hFont, FALSE);
  return hWnd;
}

BOOL CALLBACK DlgBarEditProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  int i;

  if (uMsg == WM_INITDIALOG)
  {
    HFONT hFont=(HFONT)lParam;
    HWND hWnd;

    SetWindowTextWide(hDlg, L"Edit toolbar menu");
    CreateDlgBarControl(hDlg, L"STATIC", L"Name", 0, 8, 6, 80, 9, -1, hFont);
    CreateDlgBarControl(hDlg, L"STATIC", L"Program path, SelectAll, command number or script.js", 0, 94, 6, 258, 9, -1, hFont);
    for (i=0; i < DLGBAR_MAX; ++i)
    {
      hWnd=CreateDlgBarControl(hDlg, L"EDIT", DlgBarItems[i].wszLabel, WS_BORDER|WS_TABSTOP|ES_AUTOHSCROLL, 8, 17 + i * 16, 82, 13, DLGBAR_NAME_CTL + i, hFont);
      SendMessage(hWnd, EM_LIMITTEXT, DLGBAR_LABEL_SIZE - 1, 0);
      hWnd=CreateDlgBarControl(hDlg, L"EDIT", DlgBarItems[i].wszCommand, WS_BORDER|WS_TABSTOP|ES_AUTOHSCROLL, 94, 17 + i * 16, 258, 13, DLGBAR_CMD_CTL + i, hFont);
      SendMessage(hWnd, EM_LIMITTEXT, MAX_PATH - 1, 0);
    }
    CreateDlgBarControl(hDlg, L"BUTTON", L"OK", WS_TABSTOP|BS_DEFPUSHBUTTON, 248, 156, 50, 14, IDOK, hFont);
    CreateDlgBarControl(hDlg, L"BUTTON", L"Cancel", WS_TABSTOP, 302, 156, 50, 14, IDCANCEL, hFont);
    return TRUE;
  }
  else if (uMsg == WM_COMMAND)
  {
    if (LOWORD(wParam) == IDOK)
    {
      for (i=0; i < DLGBAR_MAX; ++i)
      {
        GetWindowTextWide(GetDlgItem(hDlg, DLGBAR_NAME_CTL + i), DlgBarItems[i].wszLabel, DLGBAR_LABEL_SIZE);
        GetWindowTextWide(GetDlgItem(hDlg, DLGBAR_CMD_CTL + i), DlgBarItems[i].wszCommand, MAX_PATH);
      }
      SaveOptions(OF_DLGBAR);
      EndDialog(hDlg, IDOK);
    }
    else if (LOWORD(wParam) == IDCANCEL)
      EndDialog(hDlg, IDCANCEL);
    return TRUE;
  }
  return FALSE;
}

LRESULT CALLBACK NewEditDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  LRESULT lResult;

  if (uMsg == WM_GETDLGCODE)
  {
    lResult=CallWindowProcWide(lpOldEditDlgProc, hWnd, uMsg, wParam, lParam);

    if (lResult & DLGC_HASSETSEL)
    {
      lResult&=~DLGC_HASSETSEL;
    }
    return lResult;
  }
  else if (uMsg == WM_CONTEXTMENU)
  {
    ShowStandardEditMenu((HWND)wParam, hPopupEdit, lParam != -1);
  }

  return CallWindowProcWide(lpOldEditDlgProc, hWnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK NewMainProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  if (uMsg == AKD_IFEXPRESSION)
  {
    LRESULT lResult;

    bLockRefresh=TRUE;
    lResult=NewMainProcData->NextProc(hWnd, uMsg, wParam, lParam);
    bLockRefresh=FALSE;
    return lResult;
  }
  else if (uMsg == AKDN_MAIN_ONSTART_PRESHOW)
  {
    CreateToolbarWindow();
  }
  else if (uMsg == AKDN_SIZE_ONSTART)
  {
    NSIZE *ns=(NSIZE *)lParam;
    LRESULT lResult=0;
    BOOL bProcess=FALSE;

    if (hToolbarBG && hToolbar && IsWindowVisible(hToolbar))
    {
      if ((nSidePriority == TSP_TOPBOTTOM && (nToolbarSide == TBSIDE_LEFT ||
                                              nToolbarSide == TBSIDE_RIGHT)) ||
          (nSidePriority == TSP_LEFTRIGHT && (nToolbarSide == TBSIDE_TOP ||
                                              nToolbarSide == TBSIDE_BOTTOM)))
      {
        //Give more priority.
        lResult=NewMainProcData->NextProc(hWnd, uMsg, wParam, lParam);
        bProcess=TRUE;
      }

      if (nToolbarSide == TBSIDE_TOP)
      {
        SetWindowPos(hToolbarBG, 0, ns->rcCurrent.left, ns->rcCurrent.top, ns->rcCurrent.right, sizeToolbar.cy, SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOCOPYBITS|SWP_DEFERERASE);
        SetWindowPos(hToolbar, 0, 0, 0, ns->rcCurrent.right, sizeToolbar.cy, SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOCOPYBITS|SWP_DEFERERASE);
        ns->rcCurrent.top+=sizeToolbar.cy;
        ns->rcCurrent.bottom-=sizeToolbar.cy;
      }
      else if (nToolbarSide == TBSIDE_BOTTOM)
      {
        SetWindowPos(hToolbarBG, 0, ns->rcCurrent.left, ns->rcCurrent.top + ns->rcCurrent.bottom - sizeToolbar.cy, ns->rcCurrent.right, sizeToolbar.cy, SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOCOPYBITS|SWP_DEFERERASE);
        SetWindowPos(hToolbar, 0, 0, 0, ns->rcCurrent.right, sizeToolbar.cy, SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOCOPYBITS|SWP_DEFERERASE);
        ns->rcCurrent.bottom-=sizeToolbar.cy;
      }
      else if (nToolbarSide == TBSIDE_LEFT)
      {
        SetWindowPos(hToolbarBG, 0, ns->rcCurrent.left, ns->rcCurrent.top, sizeToolbar.cx, ns->rcCurrent.bottom, SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOCOPYBITS|SWP_DEFERERASE);
        SetWindowPos(hToolbar, 0, 0, 0, sizeToolbar.cx, ns->rcCurrent.bottom, SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOCOPYBITS|SWP_DEFERERASE);
        ns->rcCurrent.left+=sizeToolbar.cx;
        ns->rcCurrent.right-=sizeToolbar.cx;
      }
      else if (nToolbarSide == TBSIDE_RIGHT)
      {
        SetWindowPos(hToolbarBG, 0, ns->rcCurrent.left + ns->rcCurrent.right - sizeToolbar.cx, ns->rcCurrent.top, sizeToolbar.cx, ns->rcCurrent.bottom, SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOCOPYBITS|SWP_DEFERERASE);
        SetWindowPos(hToolbar, 0, 0, 0, sizeToolbar.cx, ns->rcCurrent.bottom, SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOCOPYBITS|SWP_DEFERERASE);
        ns->rcCurrent.right-=sizeToolbar.cx;
      }
      if (bProcess) return lResult;
    }
  }
  else if (uMsg == AKDN_MAIN_ONFINISH)
  {
    NewMainProcData->NextProc(hWnd, uMsg, wParam, lParam);
    if (hWndMainDlg) SendMessage(hWndMainDlg, WM_COMMAND, IDCANCEL, 0);
    UninitMain();
    return FALSE;
  }

  //Call next procedure
  return NewMainProcData->NextProc(hWnd, uMsg, wParam, lParam);
}

void CALLBACK NewMainProcRet(CWPRETSTRUCT *cwprs)
{
  if (cwprs->message == AKDN_DLLCALL ||
      cwprs->message == AKDN_DLLUNLOAD ||
      cwprs->message == AKDN_FRAME_NOWINDOWS ||
      (cwprs->message == AKDN_FRAME_ACTIVATE && !(cwprs->wParam & FWA_NOVISUPDATE)))
  {
    if (cwprs->message == AKDN_DLLCALL)
    {
      PLUGINDATA *pd=(PLUGINDATA *)cwprs->lParam;

      if (pd->dwSupport & PDS_GETSUPPORT)
        goto NextProc;
      if (!xstrcmpiW(pd->wszFunction, L"ContextMenu::Show"))
        goto NextProc;
    }
    if (!bLockRefresh)
      PostMessage(hToolbarBG, AKDLL_REFRESH, 0, 0);
  }
  else if (cwprs->message == WM_ACTIVATE)
  {
    if (nFocusChanged == -1)
      nFocusChanged=1;
    if (cwprs->hwnd == hMainWnd && LOWORD(cwprs->wParam) != WA_INACTIVE)
    {
      if (!bLockRefresh)
        PostMessage(hToolbarBG, AKDLL_REFRESH, 0, 0);
    }
  }
  else if (cwprs->message == WM_COMMAND)
  {
    if (cwprs->hwnd == hMainWnd)
    {
      if (!bLockRefresh)
        PostMessage(hToolbarBG, AKDLL_REFRESH, 0, 0);
    }
  }
  else if (cwprs->message == WM_NOTIFY)
  {
    if (cwprs->wParam == ID_EDIT)
    {
      if (((NMHDR *)cwprs->lParam)->code == AEN_MODIFY)
      {
        if (!bLockRefresh)
          PostMessage(hToolbarBG, AKDLL_REFRESH, 0, 0);
      }
      else if (((NMHDR *)cwprs->lParam)->code == EN_SELCHANGE)
      {
        if (!bLockRefresh)
          PostMessage(hToolbarBG, AKDLL_REFRESH, 0, 0);
      }
    }
  }

  //Call next procedure
  NextProc:
  if (cwprs->hwnd == hMainWnd)
  {
    if (NewMainProcRetData->NextProc)
      NewMainProcRetData->NextProc(cwprs);
  }
  else
  {
    if (NewFrameProcRetData->NextProc)
      NewFrameProcRetData->NextProc(cwprs);
  }
}

LRESULT CALLBACK ToolbarBGProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  if (uMsg == AKDLL_RECREATE)
  {
    DestroyToolbarWindow(FALSE);
    CreateToolbarWindow();
    SendMessage(hMainWnd, AKD_RESIZE, 0, 0);
  }
  else if (uMsg == AKDLL_REFRESH)
  {
    if (hToolbar) UpdateToolbar(&hStackToolbar);
  }
  else if (uMsg == WM_CLIPBOARDUPDATE)
  {
    //Clipboard changed (maybe in another program): Paste button state may have changed.
    if (!bLockRefresh)
      PostMessage(hWnd, AKDLL_REFRESH, 0, 0);
  }
  else if (uMsg == AKDLL_SETUP)
  {
    if (!hWndMainDlg)
      hWndMainDlg=CreateDialogWide(hInstanceDLL, MAKEINTRESOURCEW(IDD_SETUP), hMainWnd, (DLGPROC)MainDlgProc);
    else
      SetActiveWindow(hWndMainDlg);
  }
  else if (uMsg == WM_ERASEBKGND)
  {
    return 0;
  }
  else if (uMsg == WM_NOTIFY)
  {
    if (((NMHDR *)lParam)->hwndFrom == hToolbar && ((NMHDR *)lParam)->code == NM_CUSTOMDRAW)
    {
      //Added: paint the vertical bar of SEPARATOR2
      LPNMTBCUSTOMDRAW lpcd=(LPNMTBCUSTOMDRAW)lParam;

      if (lpcd->nmcd.dwDrawStage == CDDS_PREPAINT)
        return CDRF_NOTIFYITEMDRAW;
      if (lpcd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT)
      {
        if (lpcd->nmcd.dwItemSpec == SEPARATOR2_ID)
        {
          //Bar is centred in the space, as tall as the icons and vertically centred
          RECT rcBar=lpcd->nmcd.rc;
          int nThick=HIWORD(lpcd->nmcd.lItemlParam);
          int nOffset;
          HBRUSH hBrush;

          if (!nThick)
            nThick=(sizeIcon.cx > 32)?SEPARATOR2_THICK_LARGE:SEPARATOR2_THICK_SMALL;
          if (nThick > rcBar.right - rcBar.left)
            nThick=rcBar.right - rcBar.left;
          rcBar.left+=((rcBar.right - rcBar.left) - nThick) / 2;
          rcBar.right=rcBar.left + nThick;

          nOffset=((rcBar.bottom - rcBar.top) - sizeIcon.cy) / 2;
          if (nOffset > 0)
          {
            rcBar.top+=nOffset;
            rcBar.bottom=rcBar.top + sizeIcon.cy;
          }
          if (hBrush=CreateSolidBrush(SEPARATOR2_COLOR))
          {
            FillRect(lpcd->nmcd.hdc, &rcBar, hBrush);
            DeleteObject(hBrush);
          }
          return CDRF_SKIPDEFAULT;
        }
      }
      return CDRF_DODEFAULT;
    }
    else if (((NMHDR *)lParam)->code == TTN_GETDISPINFOA)
    {
      TOOLBARITEM *lpButton;

      if (lpButton=StackGetButtonByID(&hStackToolbar, (int)((NMHDR *)lParam)->idFrom))
      {
        //WideCharToMultiByte(CP_ACP, 0, lpButton->wszButtonItem, -1, ((NMTTDISPINFOA *)lParam)->szText, 80, NULL, NULL);
        WideCharToMultiByte(CP_ACP, 0, lpButton->wszButtonItem, -1, szBuffer, BUFFER_SIZE, NULL, NULL);
        ((NMTTDISPINFOA *)lParam)->lpszText=szBuffer;
      }
    }
    else if (((NMHDR *)lParam)->code == TTN_GETDISPINFOW)
    {
      TOOLBARITEM *lpButton;

      if (lpButton=StackGetButtonByID(&hStackToolbar, (int)((NMHDR *)lParam)->idFrom))
      {
        //xstrcpynW(((NMTTDISPINFOW *)lParam)->szText, lpButton->wszButtonItem, 80);
        ((NMTTDISPINFOW *)lParam)->lpszText=lpButton->wszButtonItem;
      }
    }
    else if (((NMHDR *)lParam)->code == TBN_DROPDOWN)
    {
      TOOLBARITEM *lpButton;
      RECT rcButton;
      int nPosX;
      int nPosY;

      if ((lpButton=StackGetButtonByID(&hStackToolbar, ((NMTOOLBARA *)lParam)->iItem)) && !(lpButton->bGrayed && nGrayedIcons == GI_LEGACY))
      {
        SendMessage(hToolbar, TB_GETRECT, ((NMTOOLBARA *)lParam)->iItem, (LPARAM)&rcButton);
        ClientToScreen(hToolbar, (LPPOINT)&rcButton.left);
        ClientToScreen(hToolbar, (LPPOINT)&rcButton.right);
        nPosX=rcButton.left;
        nPosY=GetMenuPosY(lpButton, &rcButton);

        if (!lpButton->hParamMenuName.first)
        {
          //IDM_FILE_OPEN
          TrackPopupMenu(hMenuRecentFiles, TPM_LEFTBUTTON, nPosX, nPosY, 0, hMainWnd, NULL);
        }
        else
        {
          //ContextMenu::Show
          CallContextMenuShow(lpButton, nPosX, nPosY, NULL);
        }
      }
    }
  }
  else if (uMsg == WM_COMMAND)
  {
    if ((HWND)lParam == hToolbar)
    {
      CallToolbar(&hStackToolbar, LOWORD(wParam));
      return TRUE;
    }
  }

  return DefWindowProcWide(hWnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK NewToolbarProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
  if (uMsg == WM_PAINT)
  {
    if (bNewComctl32 && hStackToolbar.nSepRows && hRowListStack.nElements != 1)
    {
      //On ComCtl32.dll version 6.10 horizontal separator (TBSTATE_WRAP + TBSTYLE_SEP)
      //erased if window moved outside the screen and then moved back.
      //Use timer for more soft update not often than 100 ms.
      if (!dwPaintTimerId)
      {
        dwPaintTimerId=SetTimer(NULL, 0, 100, (TIMERPROC)PaintTimerProc);
      }
    }
  }
  else if (uMsg == WM_LBUTTONDBLCLK)
  {
    POINT pt={LOWORD(lParam), HIWORD(lParam)};

    if (SendMessage(hToolbar, TB_HITTEST, 0, (LPARAM)&pt) < 0)
    {
      PostMessage(hToolbarBG, AKDLL_SETUP, 0, 0);
    }
  }
  else if (uMsg == WM_RBUTTONDOWN)
  {
    //When left and right button pressed, after releasing window is not accept any mouse buttons actions.
    return 0;
  }
  else if (uMsg == WM_RBUTTONUP)
  {
    TOOLBARITEM *lpButton;
    POINT pt;
    int nIndex;

    //Find mouse over item
    GetCursorPos(&pt);
    ScreenToClient(hToolbar, &pt);
    nIndex=(int)SendMessage(hToolbar, TB_HITTEST, 0, (LPARAM)&pt);
    if (nIndex < 0) nIndex=(0 - nIndex) - 1;

    lpButton=StackGetButtonByIndex(&hStackToolbar, nIndex);
    ViewItemCode(lpButton);
    return 0;
  }
  return CallWindowProcWide(lpOldToolbarProc, hWnd, uMsg, wParam, lParam);
}

VOID CALLBACK PaintTimerProc(HWND hwnd, UINT uMsg, UINT_PTR idEvent, DWORD dwTime)
{
  if (dwPaintTimerId)
  {
    InvalidateRect(hToolbar, NULL, FALSE);
    UpdateWindow(hToolbar);

    KillTimer(NULL, dwPaintTimerId);
    dwPaintTimerId=0;
  }
}

BOOL CreateToolbarWindow()
{
  WNDCLASSW wndclass;
  DWORD dwStyle=0;
  BOOL bResult=TRUE;

  if (!hToolbarBG)
  {
    wndclass.style        =CS_DBLCLKS;
    wndclass.lpfnWndProc  =ToolbarBGProc;
    wndclass.cbClsExtra   =0;
    wndclass.cbWndExtra   =DLGWINDOWEXTRA;
    wndclass.hInstance    =hInstanceDLL;
    wndclass.hIcon        =NULL;
    wndclass.hCursor      =LoadCursor(NULL, IDC_ARROW);
    wndclass.hbrBackground=(HBRUSH)(UINT_PTR)(COLOR_BTNFACE + 1);
    wndclass.lpszMenuName =NULL;
    wndclass.lpszClassName=TOOLBARBACKGROUNDW;
    if (!RegisterClassWide(&wndclass)) return FALSE;

    hToolbarBG=CreateWindowExWide(0,
                          TOOLBARBACKGROUNDW,
                          NULL,
                          WS_CHILD|WS_VISIBLE|WS_CLIPCHILDREN,
                          0, 0, 0, 0,
                          hMainWnd,
                          NULL,
                          hInstanceDLL,
                          NULL);
    if (hToolbarBG)
    {
      BOOL (WINAPI *lpAddClipboardFormatListener)(HWND);

      //Windows Vista and later. Silently skipped on older systems.
      if (lpAddClipboardFormatListener=(BOOL (WINAPI *)(HWND))GetProcAddress(GetModuleHandleA("user32.dll"), "AddClipboardFormatListener"))
        lpAddClipboardFormatListener(hToolbarBG);
    }
  }

  if (nToolbarSide == TBSIDE_LEFT)
    dwStyle=CCS_VERT|CCS_NODIVIDER|CCS_NOPARENTALIGN|CCS_NORESIZE;
  else if (nToolbarSide == TBSIDE_TOP)
    dwStyle=CCS_TOP|/*CCS_NODIVIDER|*/CCS_NOPARENTALIGN|CCS_NORESIZE;
  else if (nToolbarSide == TBSIDE_RIGHT)
    dwStyle=CCS_VERT|CCS_NODIVIDER|CCS_NOPARENTALIGN|CCS_NORESIZE;
  else if (nToolbarSide == TBSIDE_BOTTOM)
    dwStyle=CCS_BOTTOM|/*CCS_NODIVIDER|*/CCS_NOPARENTALIGN|CCS_NORESIZE;

  hToolbar=CreateWindowExWide(0,
                        L"ToolbarWindow32",
                        NULL,
                        WS_CHILD|WS_VISIBLE|TBSTYLE_TOOLTIPS|/*TBSTYLE_TRANSPARENT|TBSTYLE_CUSTOMERASE|*/
                        (bFlatButtons?TBSTYLE_FLAT:0)|dwStyle,
                        0, 0, 0, 0,
                        hToolbarBG,
                        (HMENU)(UINT_PTR)IDC_TOOLBAR,
                        hInstanceDLL,
                        NULL);

  lpOldToolbarProc=(WNDPROC)GetWindowLongPtrWide(hToolbar, GWLP_WNDPROC);
  SetWindowLongPtrWide(hToolbar, GWLP_WNDPROC, (UINT_PTR)NewToolbarProc);

  dwStyle=(DWORD)SendMessage(hToolbar, TB_GETEXTENDEDSTYLE, 0, 0);
  SendMessage(hToolbar, TB_SETEXTENDEDSTYLE, 0, dwStyle|TBSTYLE_EX_DRAWDDARROWS/*|TBSTYLE_EX_DOUBLEBUFFER*/);
  SendMessage(hToolbar, TB_BUTTONSTRUCTSIZE, sizeof(TBBUTTON), 0);

  ParseRows(&hRowListStack);
  if (!CreateToolbarData(&hStackToolbar, wszToolBarText))
    bResult=FALSE;

  SetToolbarButtons(&hStackToolbar);
  UpdateToolbar(&hStackToolbar);
  return bResult;
}

BOOL ClipboardHasText()
{
  //TRUE if the clipboard holds text that can be pasted. An empty text string (for example left by
  //"echo off | clip") counts as nothing to paste. No C runtime calls are used.
  static DWORD dwCachedSeq=0;
  static BOOL bCachedValid=FALSE;
  static BOOL bCachedResult=FALSE;
  DWORD (WINAPI *lpGetClipboardSequenceNumber)(void);
  DWORD dwSeq=0;
  BOOL bHaveSeq=FALSE;
  BOOL bOpened=FALSE;
  BOOL bResult=TRUE;  //Stays TRUE when the content can not be examined.
  BOOL bKnown=FALSE;
  HANDLE hData;
  const wchar_t *wpText;
  int nTry;

  if (!IsClipboardFormatAvailable(CF_UNICODETEXT) && !IsClipboardFormatAvailable(CF_TEXT))
    return FALSE;

  //Re-examine the clipboard only when it has changed (Windows 2000 and later).
  if (lpGetClipboardSequenceNumber=(DWORD (WINAPI *)(void))GetProcAddress(GetModuleHandleA("user32.dll"), "GetClipboardSequenceNumber"))
  {
    dwSeq=lpGetClipboardSequenceNumber();
    bHaveSeq=TRUE;
    if (bCachedValid && dwCachedSeq == dwSeq)
      return bCachedResult;
  }

  for (nTry=0; nTry < 5; ++nTry)
  {
    if (OpenClipboard(NULL))
    {
      bOpened=TRUE;
      break;
    }
    Sleep(10);
  }
  if (!bOpened)
    return TRUE; //Clipboard is busy. Assume text is there and do not cache.

  //Windows converts between the text formats, so CF_UNICODETEXT works for any text.
  if (hData=GetClipboardData(CF_UNICODETEXT))
  {
    if (wpText=(const wchar_t *)GlobalLock(hData))
    {
      bResult=(wpText[0] != L'\0');
      bKnown=TRUE;
      GlobalUnlock(hData);
    }
  }
  CloseClipboard();

  if (bHaveSeq && bKnown)
  {
    dwCachedSeq=dwSeq;
    bCachedValid=TRUE;
    bCachedResult=bResult;
  }
  return bResult;
}

void SetButtonGrayed(TOOLBARITEM *lpButton, DWORD dwButtonState, BOOL bGrayed)
{
  if (nGrayedIcons == GI_NORMAL || nGrayedIcons == GI_OUTLINE || nGrayedIcons == GI_INK)
  {
    //Use our disabled image list: original icons for mode 1, outlined icons for modes 2 and 3.
    if (!(dwButtonState & TBSTATE_ENABLED) == !bGrayed)
      SendMessage(hToolbar, TB_ENABLEBUTTON, lpButton->tbb.idCommand, bGrayed?FALSE:TRUE);
  }
  else
  {
    //Legacy Windows greyed appearance. Keep the logical inactive state and ignore clicks.
    lpButton->bGrayed=bGrayed;
    if (!(dwButtonState & TBSTATE_ENABLED))
      SendMessage(hToolbar, TB_ENABLEBUTTON, lpButton->tbb.idCommand, TRUE);
  }
}

BOOL ParseInactiveColor(const wchar_t *wpText, int *lpR, int *lpG, int *lpB)
{
  //Reads three numbers (0-255) from text such as "100, 125, 200". Any other characters
  //(spaces, commas, quotes) separate the numbers. No C runtime calls are used.
  int nValues[3];
  int nCount=0;
  int nNumber;

  while (*wpText && nCount < 3)
  {
    if (*wpText >= L'0' && *wpText <= L'9')
    {
      nNumber=0;
      while (*wpText >= L'0' && *wpText <= L'9')
      {
        if (nNumber < 1000)
          nNumber=nNumber * 10 + (*wpText - L'0');
        ++wpText;
      }
      if (nNumber > 255) nNumber=255;
      nValues[nCount++]=nNumber;
    }
    else ++wpText;
  }
  if (nCount < 3)
    return FALSE;

  *lpR=nValues[0];
  *lpG=nValues[1];
  *lpB=nValues[2];
  return TRUE;
}

void ApplyInactiveColor()
{
  //Called after the options are read. Keeps the defaults embedded in the DLL when the ini file has nothing usable.
  int nR;
  int nG;
  int nB;

  if (nInactiveGray >= 0)
  {
    if (nInactiveGray > 255) nInactiveGray=255;
    nInactiveR=nInactiveGray;
    nInactiveG=nInactiveGray;
    nInactiveB=nInactiveGray;
  }
  if (wszInactiveColor[0])
  {
    if (ParseInactiveColor(wszInactiveColor, &nR, &nG, &nB))
    {
      nInactiveR=nR;
      nInactiveG=nG;
      nInactiveB=nB;
    }
  }
}

int InkNormalize(int nValue, int nInk)
{
  //Maps nInk to 0 and 255 to 255 (nInk must be below 255).
  int nResult=((nValue - nInk) * 255) / (255 - nInk);

  if (nResult < 0) nResult=0;
  if (nResult > 255) nResult=255;
  return nResult;
}

HICON CreateInactiveIcon(HICON hIcon, BOOL bInkMode)
{
  //Builds the icon shown on inactive buttons: grey line art on a transparent background.
  //Integer maths and no CRT calls only.
  ICONINFO ii;
  BITMAP bm;
  BITMAPINFO bmi;
  HDC hDC;
  HBITMAP hbmNewColor=NULL;
  HBITMAP hbmNewMask=NULL;
  HICON hNewIcon=NULL;
  BYTE *lpColor=NULL;
  BYTE *lpMask=NULL;
  BYTE *lpAlpha=NULL;
  BYTE *lpGrown=NULL;
  BYTE *lpFinal=NULL; //Alpha buffer used for the finished icon (points at lpAlpha or lpGrown).
  BYTE *lpDst=NULL;
  BYTE *lpMaskBits=NULL;
  int nWidth;
  int nHeight;
  int nCount;
  int nMaskPitch;
  int nScale;
  int nNewW;
  int nNewH;
  int nOffX;
  int nOffY;
  int nSx;
  int nSy;
  int nX0;
  int nY0;
  int nX1;
  int nY1;
  int nFx;
  int nFy;
  int nSrcAlpha;
  int nInkLum;
  int nMaxA;
  int nInkR;
  int nInkG;
  int nInkB;
  int nLum;
  int nQR;
  int nQG;
  int nQB;
  int nSumQ;
  int nValid;
  int nMean;
  int nMax;
  int nMin;
  int nDark;
  int nChroma;
  int nGate;
  int nWeight;
  int nBest;
  int nNext;
  int x;
  int y;
  int dx;
  int dy;
  int i;
  BOOL bHasAlpha=FALSE;

  if (!GetIconInfo(hIcon, &ii))
    return NULL;
  if (!ii.hbmColor || !GetObject(ii.hbmColor, sizeof(BITMAP), &bm))
    goto Free;
  nWidth=bm.bmWidth;
  nHeight=bm.bmHeight;
  if (nWidth <= 0 || nHeight <= 0)
    goto Free;
  nCount=nWidth * nHeight;

  lpColor=(BYTE *)GlobalAlloc(GPTR, nCount * 4);
  lpMask=(BYTE *)GlobalAlloc(GPTR, nCount * 4);
  lpAlpha=(BYTE *)GlobalAlloc(GPTR, nCount);
  lpGrown=(BYTE *)GlobalAlloc(GPTR, nCount);
  lpDst=(BYTE *)GlobalAlloc(GPTR, nCount * 4);
  if (!lpColor || !lpMask || !lpAlpha || !lpGrown || !lpDst)
    goto Free;

  //Read colour and mask as top-down 32-bit BGRA.
  bmi.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
  bmi.bmiHeader.biWidth=nWidth;
  bmi.bmiHeader.biHeight=-nHeight;
  bmi.bmiHeader.biPlanes=1;
  bmi.bmiHeader.biBitCount=32;
  bmi.bmiHeader.biCompression=BI_RGB;
  bmi.bmiHeader.biSizeImage=0;
  bmi.bmiHeader.biXPelsPerMeter=0;
  bmi.bmiHeader.biYPelsPerMeter=0;
  bmi.bmiHeader.biClrUsed=0;
  bmi.bmiHeader.biClrImportant=0;

  if (!(hDC=GetDC(NULL)))
    goto Free;
  if (!GetDIBits(hDC, ii.hbmColor, 0, nHeight, lpColor, &bmi, DIB_RGB_COLORS))
  {
    ReleaseDC(NULL, hDC);
    goto Free;
  }
  if (ii.hbmMask)
    GetDIBits(hDC, ii.hbmMask, 0, nHeight, lpMask, &bmi, DIB_RGB_COLORS);

  for (i=0; i < nCount; ++i)
  {
    if (lpColor[i * 4 + 3])
    {
      bHasAlpha=TRUE;
      break;
    }
  }

  //Ink mode: treat the icon's own darkest solid colour as black, so an icon drawn in one
  //colour (for example blue) is handled exactly like a black icon. Black icons are unchanged.
  if (bInkMode)
  {
    nInkLum=256;
    nInkR=0;
    nInkG=0;
    nInkB=0;

    //Most opaque pixel of the icon. Only pixels close to it are used to find the ink colour.
    nMaxA=0;
    for (i=0; i < nCount; ++i)
    {
      if (bHasAlpha)
        nSrcAlpha=lpColor[i * 4 + 3];
      else
        nSrcAlpha=(lpMask[i * 4] > 127)?0:255;
      if (nSrcAlpha > nMaxA) nMaxA=nSrcAlpha;
    }

    for (i=0; i < nCount; ++i)
    {
      if (bHasAlpha)
        nSrcAlpha=lpColor[i * 4 + 3];
      else
        nSrcAlpha=(lpMask[i * 4] > 127)?0:255;

      if (nMaxA >= 32 && nSrcAlpha >= nMaxA - 16)
      {
        nLum=(lpColor[i * 4 + 2] * 77 + lpColor[i * 4 + 1] * 150 + lpColor[i * 4] * 29) >> 8;
        if (nLum < nInkLum)
        {
          nInkLum=nLum;
          nInkB=lpColor[i * 4];
          nInkG=lpColor[i * 4 + 1];
          nInkR=lpColor[i * 4 + 2];
        }
      }
    }

    if (nInkLum <= 200)
    {
      for (i=0; i < nCount; ++i)
      {
        nValid=0;
        nSumQ=0;
        nQB=-1;
        nQG=-1;
        nQR=-1;
        if (nInkB <= 200)
        {
          nQB=InkNormalize(lpColor[i * 4], nInkB);
          nSumQ+=nQB;
          ++nValid;
        }
        if (nInkG <= 200)
        {
          nQG=InkNormalize(lpColor[i * 4 + 1], nInkG);
          nSumQ+=nQG;
          ++nValid;
        }
        if (nInkR <= 200)
        {
          nQR=InkNormalize(lpColor[i * 4 + 2], nInkR);
          nSumQ+=nQR;
          ++nValid;
        }
        if (nValid)
        {
          nMean=nSumQ / nValid;
          lpColor[i * 4]=(BYTE)((nQB >= 0)?nQB:nMean);
          lpColor[i * 4 + 1]=(BYTE)((nQG >= 0)?nQG:nMean);
          lpColor[i * 4 + 2]=(BYTE)((nQR >= 0)?nQR:nMean);
        }
      }
    }
  }

  //Weight 0-255 per pixel: opaque and dark = strong, light or transparent = 0.
  for (i=0; i < nCount; ++i)
  {
    if (bHasAlpha)
      nSrcAlpha=lpColor[i * 4 + 3];
    else
      nSrcAlpha=(lpMask[i * 4] > 127)?0:255; //Mask bit 1 = transparent.

    //Darkness = how far the brightest channel is from white. Black = 255, white = 0.
    nMax=lpColor[i * 4 + 2];
    nMin=lpColor[i * 4 + 2];
    if (lpColor[i * 4 + 1] > nMax) nMax=lpColor[i * 4 + 1];
    if (lpColor[i * 4] > nMax) nMax=lpColor[i * 4];
    if (lpColor[i * 4 + 1] < nMin) nMin=lpColor[i * 4 + 1];
    if (lpColor[i * 4] < nMin) nMin=lpColor[i * 4];
    nDark=255 - nMax;
    nChroma=nMax - nMin;

    //Pale tones vanish, black stays.
    if (nDark <= INACTIVE_DARK_FLOOR)
      nDark=0;
    else
      nDark=((nDark - INACTIVE_DARK_FLOOR) * 255) / (255 - INACTIVE_DARK_FLOOR);

    //Coloured pixels vanish, black and grey stay.
    if (nChroma <= INACTIVE_CHROMA_LOW)
      nGate=255;
    else if (nChroma >= INACTIVE_CHROMA_HIGH)
      nGate=0;
    else
      nGate=((INACTIVE_CHROMA_HIGH - nChroma) * 255) / (INACTIVE_CHROMA_HIGH - INACTIVE_CHROMA_LOW);

    nWeight=(nDark * nGate) / 255;
    nWeight=(nWeight * nSrcAlpha * INACTIVE_GAIN) / (255 * 100);
    lpAlpha[i]=(BYTE)((nWeight > 255)?255:nWeight);
    lpGrown[i]=(BYTE)nSrcAlpha; //Temporarily retain the source opacity.
  }

  //Add the outer edge of every opaque shape. This also handles icons made entirely
  //from solid colours, which have no black line for the dark-pixel detector to find.
  for (y=0; y < nHeight; ++y)
  {
    for (x=0; x < nWidth; ++x)
    {
      i=y * nWidth + x;
      if (lpGrown[i] >= 128)
      {
        BOOL bEdge=FALSE;
        for (dy=-1; dy <= 1 && !bEdge; ++dy)
        {
          for (dx=-1; dx <= 1; ++dx)
          {
            if (dx == 0 && dy == 0)
              continue;
            if (x + dx < 0 || x + dx >= nWidth || y + dy < 0 || y + dy >= nHeight ||
                lpGrown[(y + dy) * nWidth + (x + dx)] < 128)
            {
              bEdge=TRUE;
              break;
            }
          }
        }
        if (bEdge)
          lpAlpha[i]=255;
      }
    }
  }

  //Thicken lines (max filter).
  for (y=0; y < nHeight; ++y)
  {
    for (x=0; x < nWidth; ++x)
    {
      nBest=0;
      for (dy=-INACTIVE_GROW; dy <= INACTIVE_GROW; ++dy)
      {
        for (dx=-INACTIVE_GROW; dx <= INACTIVE_GROW; ++dx)
        {
          if (y + dy < 0 || y + dy >= nHeight || x + dx < 0 || x + dx >= nWidth)
            continue;
          nNext=lpAlpha[(y + dy) * nWidth + (x + dx)];
          if (nNext > nBest) nBest=nNext;
        }
      }
      lpGrown[y * nWidth + x]=(BYTE)nBest;
    }
  }

  //Reduce the icon to INACTIVE_SCALE percent, centred in the same canvas.
  //Bilinear sampling with 8-bit fractions. Result is stored in lpAlpha.
  nScale=INACTIVE_SCALE; //Kept in a variable so any value (also 100) compiles without constant-condition warnings.
  if (nScale > 0 && nScale < 100)
  {
    nNewW=(nWidth * nScale + 50) / 100;
    nNewH=(nHeight * nScale + 50) / 100;
    if (nNewW < 1) nNewW=1;
    if (nNewH < 1) nNewH=1;
    nOffX=(nWidth - nNewW) / 2;
    nOffY=(nHeight - nNewH) / 2;

    for (y=0; y < nHeight; ++y)
    {
      for (x=0; x < nWidth; ++x)
      {
        i=y * nWidth + x;
        if (x < nOffX || x >= nOffX + nNewW || y < nOffY || y >= nOffY + nNewH)
        {
          lpAlpha[i]=0;
          continue;
        }

        //Source position in 1/256 pixel units, pixel centres aligned.
        nSx=(((x - nOffX) * 2 + 1) * nWidth * 128) / nNewW - 128;
        nSy=(((y - nOffY) * 2 + 1) * nHeight * 128) / nNewH - 128;
        if (nSx < 0) nSx=0;
        if (nSy < 0) nSy=0;
        if (nSx > (nWidth - 1) * 256) nSx=(nWidth - 1) * 256;
        if (nSy > (nHeight - 1) * 256) nSy=(nHeight - 1) * 256;
        nX0=nSx >> 8;
        nY0=nSy >> 8;
        nFx=nSx & 255;
        nFy=nSy & 255;
        nX1=(nX0 + 1 < nWidth)?nX0 + 1:nX0;
        nY1=(nY0 + 1 < nHeight)?nY0 + 1:nY0;

        nBest=(((lpGrown[nY0 * nWidth + nX0] * (256 - nFx) + lpGrown[nY0 * nWidth + nX1] * nFx) * (256 - nFy)) +
               ((lpGrown[nY1 * nWidth + nX0] * (256 - nFx) + lpGrown[nY1 * nWidth + nX1] * nFx) * nFy)) >> 16;
        lpAlpha[i]=(BYTE)((nBest > 255)?255:nBest);
      }
    }
    lpFinal=lpAlpha;
  }
  else
  {
    //No copy loop here: the compiler would turn it into a memcpy call and this plugin is linked without the C runtime.
    lpFinal=lpGrown;
  }

  //Build the new bitmaps.
  nMaskPitch=((nWidth + 15) / 16) * 2;
  lpMaskBits=(BYTE *)GlobalAlloc(GPTR, nMaskPitch * nHeight);
  if (!lpMaskBits)
  {
    ReleaseDC(NULL, hDC);
    goto Free;
  }
  for (y=0; y < nHeight; ++y)
  {
    for (x=0; x < nWidth; ++x)
    {
      i=y * nWidth + x;
      lpDst[i * 4]=(BYTE)nInactiveB;
      lpDst[i * 4 + 1]=(BYTE)nInactiveG;
      lpDst[i * 4 + 2]=(BYTE)nInactiveR;
      lpDst[i * 4 + 3]=lpFinal[i];
      if (lpFinal[i] < 128) //Mask bit 1 = transparent.
        lpMaskBits[y * nMaskPitch + (x >> 3)]|=(BYTE)(0x80 >> (x & 7));
    }
  }
  hbmNewColor=CreateBitmap(nWidth, nHeight, 1, 32, lpDst);
  hbmNewMask=CreateBitmap(nWidth, nHeight, 1, 1, lpMaskBits);
  ReleaseDC(NULL, hDC);

  if (hbmNewColor && hbmNewMask)
  {
    ICONINFO iiNew;

    iiNew.fIcon=TRUE;
    iiNew.xHotspot=0;
    iiNew.yHotspot=0;
    iiNew.hbmMask=hbmNewMask;
    iiNew.hbmColor=hbmNewColor;
    hNewIcon=CreateIconIndirect(&iiNew);
  }

  Free:
  if (hbmNewColor) DeleteObject(hbmNewColor);
  if (hbmNewMask) DeleteObject(hbmNewMask);
  if (ii.hbmColor) DeleteObject(ii.hbmColor);
  if (ii.hbmMask) DeleteObject(ii.hbmMask);
  if (lpColor) GlobalFree(lpColor);
  if (lpMask) GlobalFree(lpMask);
  if (lpAlpha) GlobalFree(lpAlpha);
  if (lpGrown) GlobalFree(lpGrown);
  if (lpDst) GlobalFree(lpDst);
  if (lpMaskBits) GlobalFree(lpMaskBits);
  return hNewIcon;
}

BOOL CreateToolbarData(STACKTOOLBAR *hStack, const wchar_t *wpText)
{
  ROWITEM *lpRowItem=NULL;
  TOOLBARITEM *lpButton;
  TOOLBARITEM *lpLastButton=NULL;
  TOOLBARITEM *lpNextRowItemFirstButton=NULL;
  EXTPARAM *lpParameter;
  STACKEXTPARAM hParamButton={0};
  STACKEXTPARAM hParamMenuName={0};
  STACKEXTPARAM hParamStack={0};
  IFEXPRESSION ie;
  wchar_t wszButtonItem[MAX_PATH];
  wchar_t wszMethodName[MAX_PATH];
  wchar_t wszIconFile[MAX_PATH];
  const wchar_t *wpTextBegin=wpText;
  const wchar_t *wpCount=wpText;
  const wchar_t *wpLineBegin;
  const wchar_t *wpErrorBegin=wpText;
  const wchar_t *wpStrEnd;
  wchar_t *wpFileName;
  HICON hIcon;
  HICON hAdjustIcon;
  DWORD dwAction;
  DWORD dwNewFlags=0;
  DWORD dwSetFlags=0;
  int nFlagCountNoSDI=0;
  int nFlagCountNoMDI=0;
  int nFlagCountNoPMDI=0;
  int nFlagCountNoFileExistAll=0;
  int nFlagCountNoFileExistMore=0;
  int nFlagCountSkipIfAll=0;
  int nFlagCountSkipIfMore=0;
  int nFlagCountStateIf=0;
  STATEIF *lpStateIf=NULL;
  INT_PTR nIfResult;
  DWORD dwStyle;
  int nPlus;
  int nMinus;
  int nFileIconIndex;
  int nItemBitmap=0;
  int nItemCommand=0;
  int nSetCmp;
  int nUnsetCmp;
  int nMessageID;
  BOOL bQuote;
  BOOL bMethod;
  BOOL bSeparator2;
  const wchar_t *wpWordBegin;
  const wchar_t *wpSep2Param;
  INT_PTR nSep2Num;
  INT_PTR nSep2Den;
  INT_PTR nSep2Thick;
  int nSep2I;
  BOOL bPrevSeparator=FALSE;
  BOOL bInRow=TRUE;

  if (wpCount)
  {
    if (nBigIcons == BIS_ICON32)
    {
      sizeIcon.cx=48 /*GetSystemMetrics(SM_CXICON)*/;
      sizeIcon.cy=48 /*GetSystemMetrics(SM_CYICON)*/;
    }
    else if (nBigIcons == BIS_ICON24)
    {
      sizeIcon.cx=40;
      sizeIcon.cy=40;
    }
    else
    {
      sizeIcon.cx=32 /*GetSystemMetrics(SM_CXSMICON)*/;
      sizeIcon.cy=32 /*GetSystemMetrics(SM_CYSMICON)*/;
    }
    hStack->hImageList=ImageList_Create(sizeIcon.cx, sizeIcon.cy, (nIconsBit == 16?ILC_COLOR16:ILC_COLOR32)|ILC_MASK, 0, 0);
    ImageList_SetBkColor(hStack->hImageList, GetSysColor(COLOR_BTNFACE));

    if (nGrayedIcons == GI_NORMAL || nGrayedIcons == GI_OUTLINE || nGrayedIcons == GI_INK)
    {
      //Separate inactive images: normal icons (mode 1) or grey outlines (modes 2 and 3).
      hStack->hDisabledImageList=ImageList_Create(sizeIcon.cx, sizeIcon.cy, (nIconsBit == 16?ILC_COLOR16:ILC_COLOR32)|ILC_MASK, 0, 0);
      ImageList_SetBkColor(hStack->hDisabledImageList, GetSysColor(COLOR_BTNFACE));
    }

    //Rows
    hStack->nRows=1;
    hStack->nSepRows=0;

    if (hRowListStack.nElements)
    {
      if (lpRowItem=GetRow(&hRowListStack, hStack->nRows))
      {
        lpNextRowItemFirstButton=GetFirstToolbarItemOfNextRow(lpRowItem);
        bInRow=TRUE;
      }
      else
      {
        lpNextRowItemFirstButton=NULL;
        bInRow=FALSE;
      }
    }

    while (*wpCount)
    {
      bMethod=FALSE;
      lpButton=NULL;
      hIcon=NULL;
      MethodFreeParameters(&hParamMenuName);
      if (!SkipComment(&wpCount)) break;
      wpLineBegin=wpCount;
      wpErrorBegin=wpLineBegin;

      //Set options
      if (!(nSetCmp=xstrcmpnW(L"SET(", wpCount, (UINT_PTR)-1)) ||
          !(nUnsetCmp=xstrcmpnW(L"UNSET(", wpCount, (UINT_PTR)-1)))
      {
        if (!nSetCmp)
        {
          dwNewFlags=(DWORD)xatoiW(wpCount + 4, &wpCount);
          MethodComment(wpCount, &wpCount);

          if (dwNewFlags & CCMS_NOSDI)
            ++nFlagCountNoSDI;
          if (dwNewFlags & CCMS_NOMDI)
            ++nFlagCountNoMDI;
          if (dwNewFlags & CCMS_NOPMDI)
            ++nFlagCountNoPMDI;
          if (dwNewFlags & CCMS_NOFILEEXIST)
          {
            if (*wpCount != L',')
            {
              nMessageID=STRID_PARSEMSG_NOCOMMA;
              goto Error;
            }
            MethodComment(wpCount + 1, &wpCount);

            GetWord(wpCount, wszButtonItem, MAX_PATH, &wpCount, &bQuote);

            if (nFlagCountNoFileExistMore)
              ++nFlagCountNoFileExistMore;
            if (!(dwSetFlags & CCMS_NOFILEEXIST))
            {
              if (*wszButtonItem && bQuote)
              {
                if (TranslateFileString(wszButtonItem, wszBuffer, BUFFER_SIZE))
                {
                  if (SearchPathWide(NULL, wszBuffer, NULL, MAX_PATH, wszButtonItem, &wpFileName))
                    dwNewFlags&=~CCMS_NOFILEEXIST;
                }
              }
              if (dwNewFlags & CCMS_NOFILEEXIST)
                ++nFlagCountNoFileExistMore;
            }
            ++nFlagCountNoFileExistAll;
          }
          if (dwNewFlags & CCMS_SKIPIF)
          {
            if (*wpCount != L',')
            {
              nMessageID=STRID_PARSEMSG_NOCOMMA;
              goto Error;
            }
            MethodComment(wpCount + 1, &wpCount);

            ie.dwFlags=IEF_METHOD;
            nIfResult=SendMessage(hMainWnd, AKD_IFEXPRESSION, (WPARAM)wpCount, (LPARAM)&ie);
            wpCount=ie.wpEnd;
            if (ie.nError)
            {
              nMessageID=(ie.nError - 1) + STRID_IF_NOCOMMA;
              goto Error;
            }

            if (nFlagCountSkipIfMore)
              ++nFlagCountSkipIfMore;
            if (!(dwSetFlags & CCMS_SKIPIF))
            {
              if (nIfResult)
                dwNewFlags&=~CCMS_SKIPIF;
              if (dwNewFlags & CCMS_SKIPIF)
                ++nFlagCountSkipIfMore;
            }
            ++nFlagCountSkipIfAll;
          }
          if (dwNewFlags & CCMS_CHECKIF)
          {
            if (*wpCount != L',')
            {
              nMessageID=STRID_PARSEMSG_NOCOMMA;
              goto Error;
            }
            MethodComment(wpCount + 1, &wpCount);

            ie.dwFlags=IEF_STACKEXTPARAM|IEF_PARSEONLY;
            ie.sep=&hParamStack;
            SendMessage(hMainWnd, AKD_IFEXPRESSION, (WPARAM)wpCount, (LPARAM)&ie);
            wpCount=ie.wpEnd;
            if (!(ie.dwFlags & IEF_IF))
            {
              nMessageID=STRID_IF_UNKNOWNMETHOD;
              goto Error;
            }
            if (ie.nError)
            {
              nMessageID=(ie.nError - 1) + STRID_IF_NOCOMMA;
              goto Error;
            }
            if (hParamStack.nElements != 1 && hParamStack.nElements != 3)
            {
              nMessageID=STRID_IF_WRONGPARAMCOUNT;
              goto Error;
            }
            if (xstrstrW(hParamStack.first->wpString, -1, L"\"Scripts::Main\"", -1, FALSE, NULL, &wpStrEnd) &&
                xstrcmpnW(L", 5", wpStrEnd, (UINT_PTR)-1) && xstrcmpnW(L", 6", wpStrEnd, (UINT_PTR)-1))
            {
              MethodFreeParameters(&hParamStack);
              nMessageID=STRID_IF_SCRIPTDENIED;
              goto Error;
            }
            if (!StackInsertAfter((stack **)&hStack->hStateIfStack.first, (stack **)&hStack->hStateIfStack.last, (stack *)lpStateIf, (stack **)&lpStateIf, sizeof(STATEIF)))
            {
              lpStateIf->dwFlags=IEF_IF;
              lpStateIf->hParamStack=hParamStack;
              xmemset(&hParamStack, 0, sizeof(STACKEXTPARAM));
            }
            ++nFlagCountStateIf;
          }
          dwSetFlags|=dwNewFlags;
        }
        else if (!nUnsetCmp)
        {
          dwNewFlags=(DWORD)xatoiW(wpCount + 6, &wpCount);

          if (dwNewFlags & CCMS_NOSDI)
          {
            if (nFlagCountNoSDI <= 0)
              goto UnsetError;
            if (--nFlagCountNoSDI > 0)
              dwNewFlags&=~CCMS_NOSDI;
          }
          if (dwNewFlags & CCMS_NOMDI)
          {
            if (nFlagCountNoMDI <= 0)
              goto UnsetError;
            if (--nFlagCountNoMDI > 0)
              dwNewFlags&=~CCMS_NOMDI;
          }
          if (dwNewFlags & CCMS_NOPMDI)
          {
            if (nFlagCountNoPMDI <= 0)
              goto UnsetError;
            if (--nFlagCountNoPMDI > 0)
              dwNewFlags&=~CCMS_NOPMDI;
          }
          if (dwNewFlags & CCMS_NOFILEEXIST)
          {
            if (--nFlagCountNoFileExistAll < 0)
              goto UnsetError;
            if (nFlagCountNoFileExistMore && --nFlagCountNoFileExistMore > 0)
              dwNewFlags&=~CCMS_NOFILEEXIST;
          }
          if (dwNewFlags & CCMS_SKIPIF)
          {
            if (--nFlagCountSkipIfAll < 0)
              goto UnsetError;
            if (nFlagCountSkipIfMore && --nFlagCountSkipIfMore > 0)
              dwNewFlags&=~CCMS_SKIPIF;
          }
          if (dwNewFlags & CCMS_CHECKIF)
          {
            if (--nFlagCountStateIf < 0)
              goto UnsetError;
            if (lpStateIf)
              lpStateIf=lpStateIf->prev;
            if (lpStateIf)
              dwNewFlags&=~CCMS_CHECKIF;
          }
          dwSetFlags&=~dwNewFlags;
        }
        MethodComment(wpCount, &wpCount);
        if (*wpCount != L')')
        {
          nMessageID=STRID_PARSEMSG_NOCLOSEPARENTHESIS;
          goto Error;
        }
        MethodComment(wpCount + 1, &wpCount);
        if (*wpCount != L'\r' && *wpCount != L'\0')
        {
          nMessageID=STRID_PARSEMSG_NOEOL;
          goto Error;
        }
        if (!NextLine(&wpCount)) break;
        continue;

        UnsetError:
        nMessageID=STRID_PARSEMSG_NOOPENSET;
        goto Error;
      }
      //Skip line if skip flag set
      if (IsFlagOn(dwSetFlags, CCMS_NOSDI|CCMS_NOMDI|CCMS_NOPMDI|CCMS_NOFILEEXIST|CCMS_SKIPIF))
      {
        if (!NextLine(&wpCount)) break;
        continue;
      }

      if (*wpCount == L'-')
      {
        nMinus=1;
        ++wpCount;
      }
      else nMinus=0;
      wpWordBegin=wpCount;
      while (*wpWordBegin == L' ' || *wpWordBegin == L'\t') ++wpWordBegin;
      GetWord(wpCount, wszButtonItem, MAX_PATH, &wpCount, &bQuote);

      //Added: detect "SEPARATOR2" with or without "(fraction, thickness)"
      bSeparator2=FALSE;
      if (!bQuote)
      {
        for (nSep2I=0; L"SEPARATOR2"[nSep2I] && wszButtonItem[nSep2I] == L"SEPARATOR2"[nSep2I]; ++nSep2I);
        if (!L"SEPARATOR2"[nSep2I] && (wszButtonItem[nSep2I] == L'\0' || wszButtonItem[nSep2I] == L'('))
          bSeparator2=TRUE;
      }

      if (!bQuote)
      {
        //Special item
        if (bSeparator2)
        {
          //Added: SEPARATOR2(fraction, thickness), both optional, e.g. SEPARATOR2(1/2, 3) or SEPARATOR2(,3)
          nSep2Num=SEPARATOR2_DEFAULT_NUM;
          nSep2Den=SEPARATOR2_DEFAULT_DEN;
          nSep2Thick=0;
          wpSep2Param=wpWordBegin + 10;
          while (*wpSep2Param == L' ' || *wpSep2Param == L'\t') ++wpSep2Param;
          if (*wpSep2Param == L'(')
          {
            ++wpSep2Param;
            while (*wpSep2Param == L' ' || *wpSep2Param == L'\t') ++wpSep2Param;

            //Fraction
            if (*wpSep2Param >= L'0' && *wpSep2Param <= L'9')
            {
              nSep2Num=xatoiW(wpSep2Param, &wpSep2Param);
              nSep2Den=1;
              while (*wpSep2Param == L' ' || *wpSep2Param == L'\t') ++wpSep2Param;
              if (*wpSep2Param == L'/')
              {
                ++wpSep2Param;
                while (*wpSep2Param == L' ' || *wpSep2Param == L'\t') ++wpSep2Param;
                if (*wpSep2Param >= L'0' && *wpSep2Param <= L'9')
                  nSep2Den=xatoiW(wpSep2Param, &wpSep2Param);
                else
                  nSep2Den=0;
                while (*wpSep2Param == L' ' || *wpSep2Param == L'\t') ++wpSep2Param;
              }
            }

            //Thickness
            if (*wpSep2Param == L',')
            {
              ++wpSep2Param;
              while (*wpSep2Param == L' ' || *wpSep2Param == L'\t') ++wpSep2Param;
              if (*wpSep2Param >= L'0' && *wpSep2Param <= L'9')
                nSep2Thick=xatoiW(wpSep2Param, &wpSep2Param);
              while (*wpSep2Param == L' ' || *wpSep2Param == L'\t') ++wpSep2Param;
            }

            if (*wpSep2Param != L')')
            {
              nMessageID=STRID_PARSEMSG_NOCLOSEPARENTHESIS;
              wpCount=wpSep2Param;
              goto Error;
            }
            wpCount=wpSep2Param + 1;
            if (nSep2Num < 1 || nSep2Num > SEPARATOR2_MAX_FRACTION || nSep2Den < 1 || nSep2Den > SEPARATOR2_MAX_FRACTION)
            {
              nMessageID=STRID_PARSEMSG_WRONGPARAMCOUNT;
              goto Error;
            }
            if (nSep2Thick > SEPARATOR2_MAX_THICKNESS) nSep2Thick=SEPARATOR2_MAX_THICKNESS;
          }

          if (bInRow)
          {
            if (lpButton=StackInsertBeforeButton(hStack, lpNextRowItemFirstButton))
            {
              lpLastButton=lpButton;
              if (lpRowItem && !lpRowItem->lpFirstToolbarItem)
                lpRowItem->lpFirstToolbarItem=lpButton;
              lpButton->nTextOffset=(int)(wpLineBegin - wpTextBegin);

              //Created as a disabled, image-less button (not TBSTYLE_SEP): the toolbar always sends
              //custom-draw notifications for buttons, and the width is set in SetToolbarButtons.
              lpButton->tbb.iBitmap=-2;  //I_IMAGENONE
              lpButton->tbb.idCommand=SEPARATOR2_ID;
              lpButton->tbb.fsState=0;   //Not enabled, so it can't be clicked or highlighted
              lpButton->tbb.fsStyle=TBSTYLE_BUTTON;
              //Numerator, denominator and thickness, read back as lItemlParam in custom draw
              lpButton->tbb.dwData=MAKELONG(MAKEWORD((BYTE)nSep2Num, (BYTE)nSep2Den), (WORD)nSep2Thick);
              lpButton->tbb.iString=0;
            }
          }
          bPrevSeparator=FALSE;
          bMethod=TRUE;
        }
        else if (!xstrcmpW(wszButtonItem, L"SEPARATOR") ||
            !xstrcmpW(wszButtonItem, L"SEPARATOR1"))
        {
          if (bInRow && (!bPrevSeparator || !xstrcmpW(wszButtonItem, L"SEPARATOR")))
          {
            if (lpButton=StackInsertBeforeButton(hStack, lpNextRowItemFirstButton))
            {
              lpLastButton=lpButton;
              if (lpRowItem && !lpRowItem->lpFirstToolbarItem)
                lpRowItem->lpFirstToolbarItem=lpButton;
              lpButton->nTextOffset=(int)(wpLineBegin - wpTextBegin);

              lpButton->tbb.iBitmap=-1;
              lpButton->tbb.idCommand=0;
              lpButton->tbb.fsState=0;
              lpButton->tbb.fsStyle=TBSTYLE_SEP;
              lpButton->tbb.dwData=0;
              lpButton->tbb.iString=0;
            }
          }
          bPrevSeparator=TRUE;
          bMethod=TRUE;
        }
        else
        {
          bPrevSeparator=FALSE;

          if (!xstrcmpW(wszButtonItem, L"BREAK"))
          {
            if (lpLastButton)
            {
              lpLastButton->tbb.fsState|=TBSTATE_WRAP;
              if (lpLastButton->tbb.fsStyle & TBSTYLE_SEP)
                ++hStack->nSepRows;
            }
            bMethod=TRUE;
            ++hStack->nRows;

            if (hRowListStack.nElements)
            {
              if (lpRowItem=GetRow(&hRowListStack, hStack->nRows))
              {
                lpNextRowItemFirstButton=GetFirstToolbarItemOfNextRow(lpRowItem);
                bInRow=TRUE;
              }
              else
              {
                lpNextRowItemFirstButton=NULL;
                bInRow=FALSE;
              }
            }
          }
          else
          {
            nMessageID=STRID_PARSEMSG_UNKNOWNSPECIAL;
            goto Error;
          }
        }
      }
      else
      {
        //Normal item
        bPrevSeparator=FALSE;
        while (*wpCount == L' ' || *wpCount == L'\t') ++wpCount;

        if (*wpCount == L'+')
        {
          ++wpCount;
          nPlus=1;
        }
        else nPlus=0;

        //Parse methods
        for (;;)
        {
          while (*wpCount == L' ' || *wpCount == L'\t') ++wpCount;
          wpErrorBegin=wpCount;

          if (!MethodGetName(wpCount, wszMethodName, MAX_PATH, &wpCount))
            break;

          if (!xstrcmpiW(wszMethodName, L"Icon"))
          {
            if (hIcon)
            {
              nMessageID=STRID_PARSEMSG_METHODALREADYDEFINED;
              goto Error;
            }
            MethodGetIcon(wpCount, wszIconFile, MAX_PATH, &nFileIconIndex, &wpCount);
            if (*(wpCount - 1) == L')') --wpCount;

            if (bInRow)
            {
              if (!*wszIconFile)
              {
                hIcon=(HICON)LoadImageA(hInstanceDLL, MAKEINTRESOURCEA(nFileIconIndex + 100), IMAGE_ICON, sizeIcon.cx, sizeIcon.cy, 0);
              }
              else
              {
                wchar_t wszPath[MAX_PATH];
                wchar_t *wpFileName;

                if (TranslateFileString(wszIconFile, wszPath, MAX_PATH))
                {
                  if (SearchPathWide(NULL, wszPath, NULL, MAX_PATH, wszIconFile, &wpFileName))
                  {
                    //if (nBigIcons)
                    //  ExtractIconExWide(wszPath, nFileIconIndex, &hIcon, NULL, 1);
                    //else
                    //  ExtractIconExWide(wszPath, nFileIconIndex, NULL, &hIcon, 1);
                    hIcon=IconExtractWide(wszPath, nFileIconIndex, sizeIcon.cx, sizeIcon.cy);
                  }
                }
              }
              if (hIcon)
              {
                if (nArrowOverlay > 0)
                {
                  //Method "Menu()" without action. Add overlay arrow.
                  if (hParamMenuName.first && !lpButton)
                  {
                    if (!hIconArrowOverlay)
                      hIconArrowOverlay=(HICON)LoadImageA(hInstanceDLL, MAKEINTRESOURCEA(nArrowOverlay == IAO_COPYNORMAL?IDI_ICONARROW1:IDI_ICONARROW2), IMAGE_ICON, sizeIcon.cx, sizeIcon.cy, 0);
                    if (hAdjustIcon=IconMenu_MixIcons(NULL, hIcon, hIconArrowOverlay, nArrowOverlay == IAO_COPYWHITEASMASK))
                    {
                      DestroyIcon(hIcon);
                      hIcon=hAdjustIcon;
                    }
                  }
                }
                ImageList_AddIcon(hStack->hImageList, hIcon);
                if (hStack->hDisabledImageList)
                {
                  if ((nGrayedIcons == GI_OUTLINE || nGrayedIcons == GI_INK) && (hAdjustIcon=CreateInactiveIcon(hIcon, nGrayedIcons == GI_INK)))
                  {
                    ImageList_AddIcon(hStack->hDisabledImageList, hAdjustIcon);
                    DestroyIcon(hAdjustIcon);
                  }
                  else
                    ImageList_AddIcon(hStack->hDisabledImageList, hIcon); //Keep indexes aligned.
                }
                DestroyIcon(hIcon);
              }
            }
          }
          else if (!xstrcmpiW(wszMethodName, L"Menu"))
          {
            if (!hParamMenuName.first)
            {
              if (!MethodParseParameters(&hParamMenuName, wpCount, &wpCount))
              {
                nMessageID=STRID_PARSEMSG_WRONGPARAMCOUNT;
                goto Error;
              }
              if (*(wpCount - 1) == L')') --wpCount;
              if (!bInRow) MethodFreeParameters(&hParamMenuName);
              bMethod=TRUE;
            }
            else
            {
              nMessageID=STRID_PARSEMSG_METHODALREADYDEFINED;
              goto Error;
            }
          }
          else
          {
            //Actions
            if (lpButton)
            {
              nMessageID=STRID_PARSEMSG_METHODALREADYDEFINED;
              goto Error;
            }

            if (!xstrcmpiW(wszMethodName, L"Command"))
              dwAction=EXTACT_COMMAND;
            else if (!xstrcmpiW(wszMethodName, L"Call"))
              dwAction=EXTACT_CALL;
            else if (!xstrcmpiW(wszMethodName, L"Exec"))
              dwAction=EXTACT_EXEC;
            else if (!xstrcmpiW(wszMethodName, L"OpenFile"))
              dwAction=EXTACT_OPENFILE;
            else if (!xstrcmpiW(wszMethodName, L"SaveFile"))
              dwAction=EXTACT_SAVEFILE;
            else if (!xstrcmpiW(wszMethodName, L"Font"))
              dwAction=EXTACT_FONT;
            else if (!xstrcmpiW(wszMethodName, L"Recode"))
              dwAction=EXTACT_RECODE;
            else if (!xstrcmpiW(wszMethodName, L"Insert"))
              dwAction=EXTACT_INSERT;
            else
              dwAction=0;

            if (!dwAction)
            {
              nMessageID=STRID_PARSEMSG_UNKNOWNMETHOD;
              goto Error;
            }

            if (bInRow)
            {
              if (lpButton=StackInsertBeforeButton(hStack, lpNextRowItemFirstButton))
              {
                lpLastButton=lpButton;
                if (lpRowItem && !lpRowItem->lpFirstToolbarItem)
                  lpRowItem->lpFirstToolbarItem=lpButton;
                lpButton->bUpdateItem=!nMinus;
                lpButton->lpStateIf=lpStateIf;
                lpButton->bAutoLoad=nPlus;
                lpButton->dwAction=dwAction;
                lpButton->nTextOffset=(int)(wpLineBegin - wpTextBegin);

                xstrcpynW(lpButton->wszButtonItem, wszButtonItem, MAX_PATH);
                lpButton->tbb.iBitmap=-1;
                lpButton->tbb.idCommand=++nItemCommand;
                lpButton->tbb.fsState=TBSTATE_ENABLED;
                lpButton->bGrayed=FALSE;
                lpButton->tbb.fsStyle=TBSTYLE_BUTTON;
                lpButton->tbb.dwData=0;
                lpButton->tbb.iString=0;
                if (!MethodParseParameters(&lpButton->hParamStack, wpCount, &wpCount))
                {
                  nMessageID=STRID_PARSEMSG_WRONGPARAMCOUNT;
                  goto Error;
                }
                if (*(wpCount - 1) == L')') --wpCount;

                if (dwAction == EXTACT_COMMAND)
                {
                  int nCommand=0;

                  if (lpParameter=MethodGetParameter(&lpButton->hParamStack, 1))
                    nCommand=(int)lpParameter->nNumber;

                  if (nCommand == IDM_FILE_OPEN)
                  {
                    lpButton->tbb.fsStyle|=TBSTYLE_DROPDOWN;
                  }
                  if (!*lpButton->wszButtonItem)
                  {
                    GetMenuStringWide(hMainMenu, nCommand, lpButton->wszButtonItem, MAX_PATH, MF_BYCOMMAND);
                  }
                }
              }
            }
            else
            {
              if (!MethodParseParameters(&hParamButton, wpCount, &wpCount))
              {
                nMessageID=STRID_PARSEMSG_WRONGPARAMCOUNT;
                goto Error;
              }
              if (*(wpCount - 1) == L')') --wpCount;
              MethodFreeParameters(&hParamButton);
            }
            bMethod=TRUE;
          }

          MethodComment(wpCount, &wpCount);
          if (*wpCount != L')')
          {
            nMessageID=STRID_PARSEMSG_NOCLOSEPARENTHESIS;
            goto Error;
          }
          ++wpCount;
        }

        if (bMethod)
        {
          if (hParamMenuName.first)
          {
            if (!lpButton)
            {
              //Method "Menu()" without action
              if (lpButton=StackInsertBeforeButton(hStack, lpNextRowItemFirstButton))
              {
                lpLastButton=lpButton;
                if (lpRowItem && !lpRowItem->lpFirstToolbarItem)
                  lpRowItem->lpFirstToolbarItem=lpButton;
                lpButton->dwAction=EXTACT_MENU;
                lpButton->nTextOffset=(int)(wpLineBegin - wpTextBegin);

                xstrcpynW(lpButton->wszButtonItem, wszButtonItem, MAX_PATH);
                lpButton->tbb.iBitmap=-1;
                lpButton->tbb.idCommand=++nItemCommand;
                lpButton->tbb.fsState=TBSTATE_ENABLED;
                lpButton->bGrayed=FALSE;
                lpButton->tbb.fsStyle=TBSTYLE_BUTTON|(nArrowOverlay == IAO_WHOLEDROPDOWN?BTNS_WHOLEDROPDOWN:0);
                lpButton->tbb.dwData=0;
                lpButton->tbb.iString=0;
              }
            }
            else lpButton->tbb.fsStyle|=TBSTYLE_DROPDOWN;

            lpButton->hParamMenuName=hParamMenuName;
            hParamMenuName.first=0;
            hParamMenuName.last=0;
            hParamMenuName.nElements=0;
          }
          if (hIcon)
          {
            lpButton->tbb.iBitmap=nItemBitmap++;
          }
        }
        else
        {
          nMessageID=STRID_PARSEMSG_NOMETHOD;
          goto Error;
        }
      }
    }
  }
  if (hRowListStack.nElements)
  {
    if (lpLastButton)
      lpLastButton->tbb.fsState|=TBSTATE_WRAP;
    if (hStack->last && hRowListStack.last->lpFirstToolbarItem)
      hStack->last->tbb.fsState&=~TBSTATE_WRAP;
  }
  else
  {
    //First button with TBSTATE_WRAP + TBSTYLE_SEP skipped in SetToolbarButtons.
    dwStyle=(DWORD)GetWindowLongPtrWide(hToolbar, GWL_STYLE);

    if (nToolbarSide == TBSIDE_BOTTOM)
    {
      if (hStack->first && (hStack->first->tbb.fsState & TBSTATE_WRAP))
      {
        if (dwStyle & CCS_NODIVIDER)
          SetWindowLongPtrWide(hToolbar, GWL_STYLE, dwStyle & ~CCS_NODIVIDER);
      }
      else
      {
        if (!(dwStyle & CCS_NODIVIDER))
          SetWindowLongPtrWide(hToolbar, GWL_STYLE, dwStyle|CCS_NODIVIDER);
      }
    }
  }
  return TRUE;

  Error:
  MethodFreeParameters(&hParamStack);
  crExtSetSel.cpMin=wpErrorBegin - wpText;
  crExtSetSel.cpMax=wpCount - wpText;

  if (!hWndMainDlg)
    PostMessage(hToolbarBG, AKDLL_SETUP, 0, 0);
  else
    PostMessage(hWndMainDlg, AKDLL_SELTEXT, 0, 0);

  xprintfW(wszBuffer, GetLangStringW(wLangModule, nMessageID), wszButtonItem, wszMethodName);
  MessageBoxW(hWndMainDlg?hWndMainDlg:NULL, wszBuffer, wszPluginTitle, MB_OK|MB_ICONERROR|(hWndMainDlg?0:MB_TOPMOST));
  return FALSE;
}

DWORD IsFlagOn(DWORD dwSetFlags, DWORD dwCheckFlags)
{
  if (!dwSetFlags) return 0;

  if ((dwCheckFlags & CCMS_NOSDI) && (dwSetFlags & CCMS_NOSDI) && nMDI == WMD_SDI)
    return CCMS_NOSDI;
  if ((dwCheckFlags & CCMS_NOMDI) && (dwSetFlags & CCMS_NOMDI) && nMDI == WMD_MDI)
    return CCMS_NOMDI;
  if ((dwCheckFlags & CCMS_NOPMDI) && (dwSetFlags & CCMS_NOPMDI) && nMDI == WMD_PMDI)
    return CCMS_NOPMDI;
  if ((dwCheckFlags & CCMS_NOFILEEXIST) && (dwSetFlags & CCMS_NOFILEEXIST))
    return CCMS_NOFILEEXIST;
  if ((dwCheckFlags & CCMS_SKIPIF) && (dwSetFlags & CCMS_SKIPIF))
    return CCMS_SKIPIF;
  if ((dwCheckFlags & CCMS_CHECKIF) && (dwSetFlags & CCMS_CHECKIF))
    return CCMS_CHECKIF;
  return 0;
}

int ParseRows(STACKROW *lpRowListStack)
{
  STACKROW hCurRowListStack;
  ROWITEM *lpRowItem;
  wchar_t *wpCount=wszRowList;
  int nRow;
  int nShow;
  BOOL bCurExist;

  xmemcpy(&hCurRowListStack, lpRowListStack, sizeof(STACKROW));
  xmemset(lpRowListStack, 0, sizeof(STACKROW));

  if (*wpCount)
  {
    while (nRow=(int)xatoiW(wpCount, (const wchar_t **)&wpCount))
    {
      nShow=ROWSHOW_ON;
      if (*wpCount == L'(')
      {
        nShow=(int)xatoiW(++wpCount, (const wchar_t **)&wpCount);
        if (*wpCount == L')') ++wpCount;
      }

      if (nShow != ROWSHOW_OFF)
      {
        if (!hCurRowListStack.nElements || GetRow(&hCurRowListStack, nRow))
          bCurExist=TRUE;
        else
          bCurExist=FALSE;

        if (nShow == ROWSHOW_ON ||
            (nShow == ROWSHOW_UNCHANGE && bCurExist) ||
            (nShow == ROWSHOW_INVERT && !bCurExist))
        {
          if (!GetRow(lpRowListStack, nRow))
          {
            if (!StackInsertIndex((stack **)&lpRowListStack->first, (stack **)&lpRowListStack->last, (stack **)&lpRowItem, -1, sizeof(ROWITEM)))
            {
              lpRowItem->nRow=nRow;
              ++lpRowListStack->nElements;
            }
          }
        }
      }

      if (*wpCount == L',')
        ++wpCount;
      else
        break;
    }
  }
  FreeRows(&hCurRowListStack);

  //Rebuild rows
  wpCount=wszRowList;
  for (lpRowItem=lpRowListStack->first; lpRowItem; lpRowItem=lpRowItem->next)
  {
    wpCount+=xprintfW(wpCount, L"%s%d", (lpRowItem == lpRowListStack->first?L"":L","), lpRowItem->nRow);
  }

  return lpRowListStack->nElements;
}

ROWITEM* GetRow(STACKROW *lpRowListStack, int nRow)
{
  ROWITEM *lpRowItem;

  for (lpRowItem=lpRowListStack->first; lpRowItem; lpRowItem=lpRowItem->next)
  {
    if (lpRowItem->nRow == nRow)
      break;
  }
  return lpRowItem;
}

TOOLBARITEM* GetFirstToolbarItemOfNextRow(ROWITEM *lpRowItem)
{
  for (lpRowItem=lpRowItem->next; lpRowItem; lpRowItem=lpRowItem->next)
  {
    if (lpRowItem->lpFirstToolbarItem)
      return lpRowItem->lpFirstToolbarItem;
  }
  return NULL;
}

void FreeRows(STACKROW *lpRowListStack)
{
  StackClear((stack **)&lpRowListStack->first, (stack **)&lpRowListStack->last);
  lpRowListStack->nElements=0;
}

void FreeToolbarData(STACKTOOLBAR *hStack)
{
  STATEIF *lpStateIf;

  for (lpStateIf=hStack->hStateIfStack.first; lpStateIf; lpStateIf=lpStateIf->next)
  {
    MethodFreeParameters(&lpStateIf->hParamStack);
  }
  StackClear((stack **)&hStack->hStateIfStack.first, (stack **)&hStack->hStateIfStack.last);

  StackFreeButton(hStack);
  if (hStack->hImageList)
  {
    ImageList_Destroy(hStack->hImageList);
    hStack->hImageList=NULL;
  }
  if (hStack->hDisabledImageList)
  {
    ImageList_Destroy(hStack->hDisabledImageList);
    hStack->hDisabledImageList=NULL;
  }
  if (hIconArrowOverlay)
  {
    DestroyIcon(hIconArrowOverlay);
    hIconArrowOverlay=NULL;
  }
  hStack->nRows=0;
  hStack->nSepRows=0;
}

void SetToolbarButtons(STACKTOOLBAR *hStack)
{
  TOOLBARITEM *lpButton;
  int nArrorWidth;
  int nRowWidth;
  int nMaxRowWidth;

  if (nBigIcons)
    nArrorWidth=10;
  else
    nArrorWidth=9;
  sizeButtons.cx=sizeIcon.cx + 8;
  sizeButtons.cy=sizeIcon.cy + 6;
  sizeToolbar.cx=sizeIcon.cx + 12;
  sizeToolbar.cy=sizeIcon.cy + 12;
  SendMessage(hToolbar, TB_SETBITMAPSIZE, 0, MAKELONG(sizeIcon.cx, sizeIcon.cy));

  nMaxRowWidth=sizeButtons.cx;
  SendMessage(hToolbar, TB_SETBUTTONSIZE, 0, MAKELONG(sizeButtons.cx, sizeButtons.cy));
  SendMessage(hToolbar, TB_SETIMAGELIST, 0, (LPARAM)hStack->hImageList);
  SendMessage(hToolbar, TB_SETDISABLEDIMAGELIST, 0, (LPARAM)hStack->hDisabledImageList);

  for (lpButton=hStack->first; lpButton; lpButton=lpButton->next)
  {
    lpButton->nButtonWidth=sizeButtons.cx;
    if (lpButton->tbb.fsStyle & TBSTYLE_DROPDOWN)
      lpButton->nButtonWidth+=nArrorWidth;
    nRowWidth=lpButton->nButtonWidth;

    ////Calculate vertical row width
    //if (nToolbarSide == TBSIDE_LEFT || nToolbarSide == TBSIDE_RIGHT)
    //{
    //  for (lpTmpButton=lpButton->prev; lpTmpButton; lpTmpButton=lpTmpButton->prev)
    //  {
    //    if (lpTmpButton->tbb.fsState & TBSTATE_WRAP)
    //      break;
    //    nRowWidth+=lpTmpButton->nButtonWidth;
    //  }
    //}

    if (lpButton->tbb.fsState & TBSTATE_WRAP)
    {
      if (nToolbarSide == TBSIDE_TOP || nToolbarSide == TBSIDE_BOTTOM)
      {
        if (lpButton->prev && lpButton->next)
          sizeToolbar.cy+=sizeButtons.cy + ((lpButton->tbb.fsStyle & TBSTYLE_SEP)?8:0);
        else
        {
          sizeToolbar.cy+=(lpButton->tbb.fsStyle & TBSTYLE_SEP)?2:0;
          //First button with TBSTATE_WRAP + TBSTYLE_SEP signal to remove CCS_NODIVIDER
          //style (already done in CreateToolbarData) and don't add this button.
          if (!lpButton->prev) continue;
        }
      }
    }
    else if (nToolbarSide == TBSIDE_LEFT || nToolbarSide == TBSIDE_RIGHT)
      lpButton->tbb.fsState|=TBSTATE_WRAP;

    nMaxRowWidth=max(nRowWidth, nMaxRowWidth);
    SendMessage(hToolbar, TB_ADDBUTTONS, 1, (LPARAM)&lpButton->tbb);

    if (lpButton->tbb.idCommand == SEPARATOR2_ID)
    {
      //Added: space width = icon width * numerator / denominator
      TBBUTTONINFOW tbi;
      int nNum=LOBYTE(LOWORD(lpButton->tbb.dwData));
      int nDen=HIBYTE(LOWORD(lpButton->tbb.dwData));
      int nWidth;

      if (nDen < 1) nDen=1;
      nWidth=(sizeIcon.cx * nNum + nDen / 2) / nDen;
      if (nWidth < 1) nWidth=1;

      xmemset(&tbi, 0, sizeof(TBBUTTONINFOW));
      tbi.cbSize=sizeof(TBBUTTONINFOW);
      tbi.dwMask=TBIF_SIZE|TBIF_BYINDEX;
      tbi.cx=(WORD)nWidth;
      //All SEPARATOR2 buttons share one command ID, so address the button just added by index
      SendMessage(hToolbar, TB_SETBUTTONINFOW, SendMessage(hToolbar, TB_BUTTONCOUNT, 0, 0) - 1, (LPARAM)&tbi);
    }
  }

  if (nToolbarSide == TBSIDE_LEFT || nToolbarSide == TBSIDE_RIGHT)
    sizeToolbar.cx=(sizeToolbar.cx - sizeButtons.cx) + nMaxRowWidth;
}

void ClearToolbarButtons()
{
  while (SendMessage(hToolbar, TB_DELETEBUTTON, 0, 0));
}

void UpdateToolbar(STACKTOOLBAR *hStack)
{
  EDITINFO ei;
  STATEIF *lpStateIf;
  TOOLBARITEM *lpButton;
  EXTPARAM *lpParameter;
  BOOL bInitMenu=FALSE;
  static BOOL bUpdating;

  if (!bUpdating)
  {
    bUpdating=TRUE;
    ei.hWndEdit=NULL;
    for (lpStateIf=hStack->hStateIfStack.first; lpStateIf; lpStateIf=lpStateIf->next)
      lpStateIf->bCalculated=FALSE;

    for (lpButton=hStack->first; lpButton; lpButton=lpButton->next)
    {
      if (lpButton->bUpdateItem)
      {
        if (lpButton->lpStateIf)
        {
          if (!lpButton->lpStateIf->nStopError)
          {
            DWORD dwButtonState;

            lpStateIf=lpButton->lpStateIf;

            if (!lpStateIf->bCalculated)
            {
              IFEXPRESSION ie;
              INT_PTR nIfTrue=0;
              INT_PTR nIfFalse=0;
              int nMessageID;
              EXPPARAM ep[]={{L"%f", 2, 0, EXPPARAM_FILE},
                             {L"%d", 2, 0, EXPPARAM_FILEDIR},
                             {L"%m", 2, (INT_PTR)hToolbar, EXPPARAM_INT},
                             {L"%i", 2, lpButton->tbb.idCommand, EXPPARAM_INT},
                             {0, 0, 0, 0}};

              SendMessage(hMainWnd, AKD_METHODEXPANDPARAMETERS, (WPARAM)&lpStateIf->hParamStack, (LPARAM)ep);
              if (lpParameter=MethodGetParameter(&lpStateIf->hParamStack, 2))
                nIfTrue=lpParameter->nNumber;
              if (lpParameter=MethodGetParameter(&lpStateIf->hParamStack, 3))
                nIfFalse=lpParameter->nNumber;

              nFocusChanged=-1;
              ie.dwFlags=lpStateIf->dwFlags|IEF_STACKEXTPARAM;
              ie.sep=&lpStateIf->hParamStack;
              lpStateIf->nValue=SendMessage(hMainWnd, AKD_IFEXPRESSION, (WPARAM)NULL, (LPARAM)&ie);
              if (ie.nError == IEE_SUCCESS && nFocusChanged == 1)
                ie.nError=IEE_FOCUSCHANGED;
              nFocusChanged=0;

              if (lpParameter)
              {
                if (lpStateIf->nValue)
                  lpStateIf->nValue=nIfTrue;
                else
                  lpStateIf->nValue=nIfFalse;
              }

              if (ie.nError)
              {
                lpStateIf->nStopError=ie.nError;
                nMessageID=(ie.nError - 1) + STRID_IF_NOCOMMA;
                xprintfW(wszBuffer, GetLangStringW(wLangModule, nMessageID), ie.wpEnd);
                MessageBoxW(hMainWnd, wszBuffer, wszPluginTitle, MB_OK|MB_ICONERROR);
                ViewItemCode(lpButton);
                return;
              }
              lpStateIf->bCalculated=TRUE;
            }
            dwButtonState=(DWORD)SendMessage(hToolbar, TB_GETSTATE, lpButton->tbb.idCommand, 0);
            if (!(dwButtonState & TBSTATE_CHECKED) != !(lpStateIf->nValue & IFS_CHECKED))
              SendMessage(hToolbar, TB_CHECKBUTTON, lpButton->tbb.idCommand, (lpStateIf->nValue & TBSTATE_CHECKED)?TRUE:FALSE);
            SetButtonGrayed(lpButton, dwButtonState, (lpStateIf->nValue & IFS_GRAYED)?TRUE:FALSE);
          }
        }
        else
        {
          if (lpButton->dwAction == EXTACT_COMMAND)
          {
            DWORD dwMenuState=0;
            DWORD dwButtonState;
            int nCommand=0;

            if (lpParameter=MethodGetParameter(&lpButton->hParamStack, 1))
              nCommand=(int)lpParameter->nNumber;

            if (nCommand)
            {
              //Special handling for the user's Save and Paste toolbar commands.
              //4105 = Save: inactive unless the current document has unsaved changes.
              //4155 = Paste: inactive unless the clipboard contains pasteable data.
              if (nCommand == 4105 || nCommand == 4155)
              {
                BOOL bCommandEnabled=FALSE;

                if (!ei.hWndEdit)
                  SendMessage(hMainWnd, AKD_GETEDITINFO, (WPARAM)NULL, (LPARAM)&ei);

                if (ei.hWndEdit && !ei.bReadOnly)
                {
                  if (nCommand == 4105)
                    bCommandEnabled=(BOOL)SendMessage(ei.hWndEdit, EM_GETMODIFY, 0, 0);
                  else // nCommand == 4155
                    //Paste is only possible when the clipboard holds some text (an empty string does not count).
                    bCommandEnabled=ClipboardHasText();
                }

                //Report the result through dwMenuState. The common code below applies it once.
                //(Calling SetButtonGrayed here is undone below, because dwMenuState would still be 0.)
                dwMenuState=bCommandEnabled?0:MF_GRAYED;
              }
              else if (nCommand == IDM_VIEW_SPLIT_WINDOW_ALL ||
                  nCommand == IDM_VIEW_SPLIT_WINDOW_WE ||
                  nCommand == IDM_VIEW_SPLIT_WINDOW_NS)
              {
                if (!ei.hWndEdit)
                  SendMessage(hMainWnd, AKD_GETEDITINFO, (WPARAM)NULL, (LPARAM)&ei);
                if (ei.hWndEdit)
                {
                  if ((nCommand == IDM_VIEW_SPLIT_WINDOW_ALL && ei.hWndClone1 && ei.hWndClone2 && ei.hWndClone3) ||
                      (nCommand == IDM_VIEW_SPLIT_WINDOW_WE && ei.hWndClone1 && !ei.hWndClone2 && !ei.hWndClone3) ||
                      (nCommand == IDM_VIEW_SPLIT_WINDOW_NS && !ei.hWndClone1 && ei.hWndClone2 && !ei.hWndClone3))
                  {
                    dwMenuState=MF_CHECKED;
                  }
                }
              }
              else
              {
                if (!bInitMenu)
                {
                  SendMessage(hMainWnd, WM_INITMENU, (WPARAM)hMainMenu, IMENU_EDIT|IMENU_CHECKS);
                  bInitMenu=TRUE;
                }
                dwMenuState=GetMenuState(hMainMenu, nCommand, MF_BYCOMMAND);
              }
              if (dwMenuState != (DWORD)-1)
              {
                dwButtonState=(DWORD)SendMessage(hToolbar, TB_GETSTATE, lpButton->tbb.idCommand, 0);
                if (!(dwMenuState & MF_CHECKED) != !(dwButtonState & TBSTATE_CHECKED))
                  SendMessage(hToolbar, TB_CHECKBUTTON, lpButton->tbb.idCommand, (dwMenuState & MF_CHECKED)?TRUE:FALSE);
                SetButtonGrayed(lpButton, dwButtonState, (dwMenuState & MF_GRAYED)?TRUE:FALSE);
              }
            }
          }
          else if (lpButton->dwAction == EXTACT_CALL)
          {
            PLUGINFUNCTION *pf;
            wchar_t *wpFunction=NULL;
            int nDllAction=0;
            BOOL bChecked;

            if (lpParameter=MethodGetParameter(&lpButton->hParamStack, 1))
              wpFunction=lpParameter->wpString;
            if (lpParameter=MethodGetParameter(&lpButton->hParamStack, 2))
              nDllAction=(int)lpParameter->nNumber;

            if (wpFunction)
            {
              bChecked=FALSE;
              if (!lpParameter && (pf=(PLUGINFUNCTION *)SendMessage(hMainWnd, AKD_DLLFINDW, (WPARAM)wpFunction, 0)))
                if (pf->bRunning) bChecked=TRUE;
              SendMessage(hToolbar, TB_CHECKBUTTON, lpButton->tbb.idCommand, bChecked);
            }
          }
        }
      }
    }
    bUpdating=FALSE;
  }
}

void ViewItemCode(TOOLBARITEM *lpButton)
{
  if (lpButton)
  {
    crExtSetSel.cpMin=lpButton->nTextOffset;
    crExtSetSel.cpMax=-1;
  }
  if (!hWndMainDlg)
    PostMessage(hToolbarBG, AKDLL_SETUP, 0, 0);
  else
    PostMessage(hWndMainDlg, AKDLL_SELTEXT, 0, 0);
}

void CallToolbar(STACKTOOLBAR *hStack, int nItem)
{
  static RECT rcButton;
  TOOLBARITEM *lpElement;
  EXTPARAM *lpParameter;
  EXPPARAM ep[]={{L"%f", 2, 0, EXPPARAM_FILE},
                 {L"%d", 2, 0, EXPPARAM_FILEDIR},
                 {L"%m", 2, (INT_PTR)hToolbar, EXPPARAM_INT},
                 {L"%i", 2, nItem, EXPPARAM_INT},
                 {L"%bl", 3, (INT_PTR)&rcButton.left, EXPPARAM_LPINT},
                 {L"%bt", 3, (INT_PTR)&rcButton.top, EXPPARAM_LPINT},
                 {L"%br", 3, (INT_PTR)&rcButton.right, EXPPARAM_LPINT},
                 {L"%bb", 3, (INT_PTR)&rcButton.bottom, EXPPARAM_LPINT},
                 {0, 0, 0, 0}};

  if (lpElement=StackGetButtonByID(hStack, nItem))
  {
    if (lpElement->bGrayed && nGrayedIcons == GI_LEGACY)
      return; //Inactive button in legacy mode (GrayedIcons=0).

    if (GetKeyState(VK_CONTROL) & 0x80)
    {
      ViewItemCode(lpElement);
      return;
    }

    SendMessage(hToolbar, TB_GETRECT, nItem, (LPARAM)&rcButton);
    ClientToScreen(hToolbar, (LPPOINT)&rcButton.left);
    ClientToScreen(hToolbar, (LPPOINT)&rcButton.right);

    if (lpElement->dwAction == EXTACT_COMMAND)
    {
      int nCommand=0;
      LPARAM lParam=0;

      if (lpParameter=MethodGetParameter(&lpElement->hParamStack, 1))
        nCommand=(int)lpParameter->nNumber;
      if (lpParameter=MethodGetParameter(&lpElement->hParamStack, 2))
        lParam=lpParameter->nNumber;

      if (nCommand)
      {
        SendMessage(hMainWnd, WM_COMMAND, nCommand, lParam);
      }
    }
    else if (lpElement->dwAction == EXTACT_CALL)
    {
      PLUGINCALLSENDW pcs;
      PLUGINCALLPOSTW *pcp;
      wchar_t *wpFunction=lpElement->hParamStack.first->wpString;
      int nStructSize;
      BOOL bCall=FALSE;

      if (lpElement->bAutoLoad)
      {
        pcs.pFunction=wpFunction;
        pcs.lParam=0;
        pcs.dwSupport=PDS_GETSUPPORT;

        if (SendMessage(hMainWnd, AKD_DLLCALLW, 0, (LPARAM)&pcs) != UD_FAILED)
        {
          if (pcs.dwSupport & PDS_NOAUTOLOAD)
          {
            xprintfW(wszBuffer, GetLangStringW(wLangModule, STRID_AUTOLOAD), wpFunction);
            MessageBoxW(hMainWnd, wszBuffer, wszPluginTitle, MB_OK|MB_ICONEXCLAMATION);
          }
          else bCall=TRUE;
        }
      }
      else bCall=TRUE;

      if (bCall)
      {
        SendMessage(hMainWnd, AKD_METHODEXPANDPARAMETERS, (WPARAM)&lpElement->hParamStack, (LPARAM)ep);

        nStructSize=MethodStructParameters(&lpElement->hParamStack, NULL);
        if (pcp=(PLUGINCALLPOSTW *)GlobalAlloc(GPTR, sizeof(PLUGINCALLPOSTW) + nStructSize))
        {
          xstrcpynW(pcp->szFunction, wpFunction, MAX_PATH);
          if (nStructSize > 0)
          {
            pcp->lParam=(LPARAM)((unsigned char *)pcp + sizeof(PLUGINCALLPOSTW));
            MethodStructParameters(&lpElement->hParamStack, (unsigned char *)pcp->lParam);
          }
          else pcp->lParam=0;

          PostMessage(hMainWnd, AKD_DLLCALLW, (lpElement->bAutoLoad?DLLCF_SWITCHAUTOLOAD|DLLCF_SAVEONEXIT:0), (LPARAM)pcp);
        }
      }
    }
    else if (lpElement->dwAction == EXTACT_EXEC)
    {
      STARTUPINFOW si;
      PROCESS_INFORMATION pi;
      wchar_t *wpCmdLine=NULL;
      wchar_t *wpWorkDir=NULL;
      BOOL bWait=FALSE;
      int nShowWindow=-1;

      SendMessage(hMainWnd, AKD_METHODEXPANDPARAMETERS, (WPARAM)&lpElement->hParamStack, (LPARAM)ep);
      if (lpParameter=MethodGetParameter(&lpElement->hParamStack, 1))
        wpCmdLine=lpParameter->wpExpanded;
      if (lpParameter=MethodGetParameter(&lpElement->hParamStack, 2))
        wpWorkDir=lpParameter->wpExpanded;
      if (lpParameter=MethodGetParameter(&lpElement->hParamStack, 3))
        bWait=(BOOL)lpParameter->nNumber;
      if (lpParameter=MethodGetParameter(&lpElement->hParamStack, 4))
        nShowWindow=(int)lpParameter->nNumber;

      if (wpCmdLine)
      {
        xmemset(&si, 0, sizeof(STARTUPINFOW));
        si.cb=sizeof(STARTUPINFOW);
        if (nShowWindow >= 0)
        {
          si.dwFlags=STARTF_USESHOWWINDOW;
          si.wShowWindow=(WORD)nShowWindow;
        }
        if (CreateProcessWide(NULL, wpCmdLine, NULL, NULL, FALSE, 0, NULL, (wpWorkDir && *wpWorkDir)?wpWorkDir:NULL, &si, &pi))
        {
          if (bWait)
          {
            WaitForSingleObject(pi.hProcess, INFINITE);
            //GetExitCodeProcess(pi.hProcess, &dwExit);
          }
          CloseHandle(pi.hProcess);
          CloseHandle(pi.hThread);
        }
      }
    }
    else if (lpElement->dwAction == EXTACT_OPENFILE ||
             lpElement->dwAction == EXTACT_SAVEFILE)
    {
      wchar_t *wpFile=NULL;
      int nCodePage=-1;
      BOOL bBOM=-1;

      SendMessage(hMainWnd, AKD_METHODEXPANDPARAMETERS, (WPARAM)&lpElement->hParamStack, (LPARAM)ep);
      if (lpParameter=MethodGetParameter(&lpElement->hParamStack, 1))
        wpFile=lpParameter->wpExpanded;
      if (lpParameter=MethodGetParameter(&lpElement->hParamStack, 2))
        nCodePage=(int)lpParameter->nNumber;
      if (lpParameter=MethodGetParameter(&lpElement->hParamStack, 3))
        bBOM=(BOOL)lpParameter->nNumber;

      if (lpElement->dwAction == EXTACT_OPENFILE)
      {
        OPENDOCUMENTW od;

        od.dwFlags=OD_ADT_BINARYERROR;
        if (nCodePage == -1) od.dwFlags|=OD_ADT_DETECTCODEPAGE;
        if (bBOM == -1) od.dwFlags|=OD_ADT_DETECTBOM;

        od.pFile=wpFile;
        od.pWorkDir=NULL;
        od.nCodePage=nCodePage;
        od.bBOM=bBOM;
        od.hDoc=NULL;
        SendMessage(hMainWnd, AKD_OPENDOCUMENTW, (WPARAM)NULL, (LPARAM)&od);
      }
      else if (lpElement->dwAction == EXTACT_SAVEFILE)
      {
        EDITINFO ei;
        SAVEDOCUMENTW sd;

        if (SendMessage(hMainWnd, AKD_GETEDITINFO, (WPARAM)NULL, (LPARAM)&ei))
        {
          if (nCodePage == -1)
            nCodePage=ei.nCodePage;
          if (bBOM == -1)
            bBOM=ei.bBOM;
          sd.pFile=wpFile;
          sd.nCodePage=nCodePage;
          sd.bBOM=bBOM;
          sd.dwFlags=SD_UPDATE;
          sd.hDoc=NULL;
          SendMessage(hMainWnd, AKD_SAVEDOCUMENTW, (WPARAM)NULL, (LPARAM)&sd);
        }
      }
    }
    else if (lpElement->dwAction == EXTACT_FONT)
    {
      EDITINFO ei;
      LOGFONTW lfNew;
      HDC hDC;
      wchar_t *wpFaceName=NULL;
      DWORD dwFontStyle=0;
      int nPointSize=0;

      SendMessage(hMainWnd, AKD_METHODEXPANDPARAMETERS, (WPARAM)&lpElement->hParamStack, (LPARAM)ep);
      if (lpParameter=MethodGetParameter(&lpElement->hParamStack, 1))
        wpFaceName=lpParameter->wpExpanded;
      if (lpParameter=MethodGetParameter(&lpElement->hParamStack, 2))
        dwFontStyle=(DWORD)lpParameter->nNumber;
      if (lpParameter=MethodGetParameter(&lpElement->hParamStack, 3))
        nPointSize=(int)lpParameter->nNumber;

      if (SendMessage(hMainWnd, AKD_GETEDITINFO, (WPARAM)NULL, (LPARAM)&ei))
      {
        if (SendMessage(hMainWnd, AKD_GETFONTW, (WPARAM)ei.hWndEdit, (LPARAM)&lfNew))
        {
          if (nPointSize)
          {
            if (hDC=GetDC(ei.hWndEdit))
            {
              lfNew.lfHeight=-MulDiv(nPointSize, GetDeviceCaps(hDC, LOGPIXELSY), 72);
              ReleaseDC(ei.hWndEdit, hDC);
            }
          }
          if (dwFontStyle != FS_NONE)
          {
            lfNew.lfWeight=(dwFontStyle == FS_FONTBOLD || dwFontStyle == FS_FONTBOLDITALIC)?FW_BOLD:FW_NORMAL;
            lfNew.lfItalic=(dwFontStyle == FS_FONTITALIC || dwFontStyle == FS_FONTBOLDITALIC)?TRUE:FALSE;
          }
          if (*wpFaceName != L'\0')
          {
            xstrcpynW(lfNew.lfFaceName, wpFaceName, LF_FACESIZE);
          }
          SendMessage(hMainWnd, AKD_SETFONTW, (WPARAM)ei.hWndEdit, (LPARAM)&lfNew);
        }
      }
    }
    else if (lpElement->dwAction == EXTACT_RECODE)
    {
      EDITINFO ei;
      TEXTRECODE tr={0};

      if (SendMessage(hMainWnd, AKD_GETEDITINFO, (WPARAM)NULL, (LPARAM)&ei))
      {
        if (lpParameter=MethodGetParameter(&lpElement->hParamStack, 1))
          tr.nCodePageFrom=(int)lpParameter->nNumber;
        if (lpParameter=MethodGetParameter(&lpElement->hParamStack, 2))
          tr.nCodePageTo=(int)lpParameter->nNumber;

        SendMessage(hMainWnd, AKD_RECODESEL, (WPARAM)ei.hWndEdit, (LPARAM)&tr);
      }
    }
    else if (lpElement->dwAction == EXTACT_INSERT)
    {
      EDITINFO ei;
      wchar_t *wpText=NULL;
      wchar_t *wpUnescText=NULL;
      int nTextLen=-1;
      int nUnescTextLen;
      DWORD dwCaret=(DWORD)-1;
      BOOL bEscSequences=FALSE;

      if (SendMessage(hMainWnd, AKD_GETEDITINFO, (WPARAM)NULL, (LPARAM)&ei))
      {
        if (!ei.bReadOnly)
        {
          SendMessage(hMainWnd, AKD_METHODEXPANDPARAMETERS, (WPARAM)&lpElement->hParamStack, (LPARAM)ep);
          if (lpParameter=MethodGetParameter(&lpElement->hParamStack, 1))
            wpText=lpParameter->wpExpanded;
          if (lpParameter=MethodGetParameter(&lpElement->hParamStack, 2))
            bEscSequences=(BOOL)lpParameter->nNumber;

          if (bEscSequences)
          {
            if (nUnescTextLen=(int)TranslateEscapeString(ei.hWndEdit, wpText, NULL, NULL))
            {
              if (wpUnescText=(wchar_t *)GlobalAlloc(GPTR, nUnescTextLen * sizeof(wchar_t)))
              {
                nTextLen=(int)TranslateEscapeString(ei.hWndEdit, wpText, wpUnescText, &dwCaret);
                wpText=wpUnescText;
              }
            }
          }
          if (wpText)
          {
            AEREPLACESELW rs;
            AECHARINDEX ciInsertPos;

            rs.pText=wpText;
            rs.dwTextLen=(UINT_PTR)nTextLen;
            rs.nNewLine=AELB_ASINPUT;
            rs.dwFlags=AEREPT_COLUMNASIS;
            rs.ciInsertStart=&ciInsertPos;
            rs.ciInsertEnd=NULL;
            SendMessage(ei.hWndEdit, AEM_REPLACESELW, 0, (LPARAM)&rs);

            if (dwCaret != (DWORD)-1)
            {
              AEINDEXOFFSET io;

              io.ciCharIn=&ciInsertPos;
              io.ciCharOut=&ciInsertPos;
              io.nOffset=dwCaret;
              io.nNewLine=AELB_ASINPUT;
              SendMessage(ei.hWndEdit, AEM_INDEXOFFSET, 0, (LPARAM)&io);
              SendMessage(ei.hWndEdit, AEM_EXSETSEL, (WPARAM)&ciInsertPos, (LPARAM)&ciInsertPos);
            }
          }
          if (wpUnescText) GlobalFree((HGLOBAL)wpUnescText);
        }
      }
    }
    else if (lpElement->dwAction == EXTACT_MENU)
    {
      int nPosX=rcButton.left;
      int nPosY=GetMenuPosY(lpElement, &rcButton);

      CallContextMenuShow(lpElement, nPosX, nPosY, NULL);
    }
  }
}

void CallContextMenuShow(TOOLBARITEM *lpButton, int nPosX, int nPosY, INT_PTR *lpnMenuHeight)
{
  if (lpButton->hParamMenuName.first)
  {
    PLUGINCALLSENDW pcs;
    DLLEXTCONTEXTMENU decm;
    unsigned char szLeft[32];
    unsigned char szBottom[32];
    unsigned char *pMenuName;

    if (bOldWindows)
    {
      xitoaA(nPosX, (char *)szLeft);
      xitoaA(nPosY, (char *)szBottom);
      pMenuName=(unsigned char *)lpButton->hParamMenuName.first->pString;
    }
    else
    {
      xitoaW(nPosX, (wchar_t *)szLeft);
      xitoaW(nPosY, (wchar_t *)szBottom);
      pMenuName=(unsigned char *)lpButton->hParamMenuName.first->wpString;
    }
    decm.dwStructSize=sizeof(DLLEXTCONTEXTMENU);
    decm.nAction=DLLA_CONTEXTMENU_SHOWSUBMENU;
    decm.pPosX=szLeft;
    decm.pPosY=szBottom;
    decm.nMenuIndex=-1;
    decm.pMenuName=pMenuName;
    decm.lpnMenuHeight=lpnMenuHeight;

    pcs.pFunction=L"ContextMenu::Show";
    pcs.lParam=(LPARAM)&decm;
    pcs.dwSupport=0;
    SendMessage(hMainWnd, AKD_DLLCALLW, 0, (LPARAM)&pcs);
  }
}

int GetMenuPosY(TOOLBARITEM *lpButton, RECT *rcButton)
{
  int nMaxY;
  INT_PTR nPosY;
  INT_PTR nMenuHeight=0;

  nPosY=rcButton->bottom;

  if (nToolbarSide != TBSIDE_TOP)
  {
    //Get menu height
    if (!lpButton->hParamMenuName.first)
    {
      //IDM_FILE_OPEN
      STACKRECENTFILE *rfs;

      if (SendMessage(hMainWnd, AKD_RECENTFILES, RF_GET, (LPARAM)&rfs))
        nMenuHeight=rfs->nElements * GetSystemMetrics(SM_CYMENU);
    }
    else
    {
      //ContextMenu::Show
      CallContextMenuShow(lpButton, 0, 0, &nMenuHeight);
    }

    //Correct y-position
    nMaxY=GetSystemMetrics(SM_CYSCREEN);

    if (nPosY + nMenuHeight > nMaxY)
    {
      nPosY=rcButton->top;
      if (nPosY + nMenuHeight <= nMaxY)
        nPosY=rcButton->top - nMenuHeight;
    }
  }
  return (int)nPosY;
}

void DestroyToolbarWindow(BOOL bDestroyBG)
{
  DestroyWindow(hToolbar);
  hToolbar=NULL;
  FreeToolbarData(&hStackToolbar);

  if (bDestroyBG)
  {
    if (hToolbarBG)
    {
      BOOL (WINAPI *lpRemoveClipboardFormatListener)(HWND);

      if (lpRemoveClipboardFormatListener=(BOOL (WINAPI *)(HWND))GetProcAddress(GetModuleHandleA("user32.dll"), "RemoveClipboardFormatListener"))
        lpRemoveClipboardFormatListener(hToolbarBG);
    }
    DestroyWindow(hToolbarBG);
    hToolbarBG=NULL;
    UnregisterClassWide(TOOLBARBACKGROUNDW, hInstanceDLL);
  }
}

TOOLBARITEM* StackInsertBeforeButton(STACKTOOLBAR *hStack, TOOLBARITEM *lpInsertBefore)
{
  TOOLBARITEM *lpElement=NULL;

  StackInsertBefore((stack **)&hStack->first, (stack **)&hStack->last, (stack *)lpInsertBefore, (stack **)&lpElement, sizeof(TOOLBARITEM));
  return lpElement;
}

TOOLBARITEM* StackGetButtonByID(STACKTOOLBAR *hStack, int nItemID)
{
  TOOLBARITEM *lpElement;

  for (lpElement=hStack->first; lpElement; lpElement=lpElement->next)
  {
    if (lpElement->tbb.idCommand == nItemID)
      return lpElement;
  }
  return NULL;
}

TOOLBARITEM* StackGetButtonByIndex(STACKTOOLBAR *hStack, int nIndex)
{
  TOOLBARITEM *lpElement;
  int nCount=0;

  for (lpElement=hStack->first; lpElement; lpElement=lpElement->next)
  {
    if (nCount++ == nIndex)
      return lpElement;
  }
  return NULL;
}

void StackFreeButton(STACKTOOLBAR *hStack)
{
  TOOLBARITEM *lpElement;

  for (lpElement=hStack->first; lpElement; lpElement=lpElement->next)
  {
    MethodFreeParameters(&lpElement->hParamStack);
    MethodFreeParameters(&lpElement->hParamMenuName);
  }
  StackClear((stack **)&hStack->first, (stack **)&hStack->last);
}

int GetWord(const wchar_t *wpText, wchar_t *wszWord, int nWordMax, const wchar_t **wppNextWord, BOOL *lpbQuote)
{
  const wchar_t *wpCount;
  wchar_t wchStopChar;

  while (*wpText == L' ' || *wpText == L'\t') ++wpText;

  if (*wpText == L'\"' || *wpText == L'\'' || *wpText == L'`')
  {
    if (lpbQuote) *lpbQuote=TRUE;
    wchStopChar=*wpText;
    wpCount=++wpText;

    //Parse: "param" or 'param' or `param`
    while (*wpCount != wchStopChar /*&& *wpCount != L'\r'*/ && *wpCount != L'\0')
      ++wpCount;

    if (wppNextWord)
    {
      *wppNextWord=wpCount;
      if (*wpCount == wchStopChar)
        ++*wppNextWord;
    }
  }
  else
  {
    if (lpbQuote) *lpbQuote=FALSE;
    wpCount=wpText;

    //Parse: param1 param2 param3
    while (*wpCount != L' ' && *wpCount != L'\t' && *wpCount != L'\r' && *wpCount != L'\0')
      ++wpCount;

    if (wppNextWord)
      *wppNextWord=wpCount;
  }
  return (int)xstrcpynW(wszWord, wpText, min(nWordMax, wpCount - wpText + 1));
}

BOOL NextLine(const wchar_t **wpText)
{
  while (**wpText != L'\r' && **wpText != L'\n' && **wpText != L'\0') ++*wpText;
  if (**wpText == L'\0') return FALSE;
  if (**wpText == L'\r') ++*wpText;
  if (**wpText == L'\n') ++*wpText;
  return TRUE;
}

BOOL SkipComment(const wchar_t **wpText)
{
  for (;;)
  {
    while (**wpText == L' ' || **wpText == L'\t' || **wpText == L'\r' || **wpText == L'\n') ++*wpText;

    if (**wpText == L';' || **wpText == L'#')
    {
      if (!NextLine(wpText))
        return FALSE;
    }
    else break;
  }
  if (**wpText == L'\0')
    return FALSE;
  return TRUE;
}

int GetFileDir(const wchar_t *wpFile, int nFileLen, wchar_t *wszFileDir, int nFileDirMax)
{
  const wchar_t *wpCount;

  if (nFileLen == -1) nFileLen=(int)xstrlenW(wpFile);

  for (wpCount=wpFile + nFileLen - 1; (INT_PTR)wpCount >= (INT_PTR)wpFile; --wpCount)
  {
    if (*wpCount == L'\\')
    {
      --wpCount;
      break;
    }
  }
  ++wpCount;
  return (int)xstrcpynW(wszFileDir, wpFile, min(nFileDirMax, wpCount - wpFile + 1));
}

INT_PTR TranslateEscapeString(HWND hWndEdit, const wchar_t *wpInput, wchar_t *wszOutput, DWORD *lpdwCaret)
{
  EDITINFO ei;
  const wchar_t *a=wpInput;
  wchar_t *b=wszOutput;
  wchar_t whex[5];
  int nDec;

  if (SendMessage(hMainWnd, AKD_GETEDITINFO, (WPARAM)hWndEdit, (LPARAM)&ei))
  {
    for (whex[4]=L'\0'; *a; ++a)
    {
      if (*a == L'\\')
      {
        if (*++a == L'\\')
        {
          if (wszOutput) *b=L'\\';
          ++b;
        }
        else if (*a == L'n')
        {
          if (ei.nNewLine == NEWLINE_MAC)
          {
            if (wszOutput) *b=L'\r';
            ++b;
          }
          else if (ei.nNewLine == NEWLINE_UNIX)
          {
            if (wszOutput) *b=L'\n';
            ++b;
          }
          else if (ei.nNewLine == NEWLINE_WIN)
          {
            if (wszOutput) *b=L'\r';
            ++b;
            if (wszOutput) *b=L'\n';
            ++b;
          }
        }
        else if (*a == L't')
        {
          if (wszOutput) *b=L'\t';
          ++b;
        }
        else if (*a == L'[')
        {
          while (*++a == L' ');

          do
          {
            whex[0]=*a;
            if (!*a) goto Error;
            whex[1]=*++a;
            if (!*a) goto Error;
            whex[2]=*++a;
            if (!*a) goto Error;
            whex[3]=*++a;
            if (!*a) goto Error;
            nDec=(int)hex2decW(whex, 4, NULL);
            if (nDec == -1) goto Error;
            while (*++a == L' ');

            if (wszOutput) *b=(wchar_t)nDec;
            ++b;
          }
          while (*a && *a != L']');

          if (!*a) goto Error;
        }
        else if (*a == L's')
        {
          CHARRANGE64 cr;

          SendMessage(hWndEdit, EM_EXGETSEL64, 0, (WPARAM)&cr);
          if (cr.cpMin != cr.cpMax)
          {
            if (wszOutput)
            {
              wchar_t *wpText;
              INT_PTR nTextLen=0;

              if (wpText=(wchar_t *)SendMessage(hMainWnd, AKD_GETSELTEXTW, (WPARAM)hWndEdit, (LPARAM)&nTextLen))
              {
                xmemcpy(b, wpText, nTextLen * sizeof(wchar_t));
                b+=nTextLen;
                SendMessage(hMainWnd, AKD_FREETEXT, 0, (LPARAM)wpText);
              }
            }
            else b+=cr.cpMax - cr.cpMin;
          }
        }
        else if (*a == L'|')
        {
          if (lpdwCaret) *lpdwCaret=(DWORD)(b - wszOutput);
        }
        else goto Error;
      }
      else
      {
        if (wszOutput) *b=*a;
        ++b;
      }
    }
    if (wszOutput)
      *b=L'\0';
    else
      ++b;
    return (b - wszOutput);
  }

  Error:
  if (wszOutput) *wszOutput=L'\0';
  return 0;
}

int TranslateFileString(const wchar_t *wpString, wchar_t *wszBuffer, int nBufferSize)
{
  //%a -AkelPad directory, %% -%
  wchar_t *wpExeDir=wszExeDir;
  wchar_t *wszSource;
  wchar_t *wpSource;
  wchar_t *wpTarget=wszBuffer;
  wchar_t *wpTargetMax=(wszBuffer ? (wszBuffer + nBufferSize) : (wchar_t *)MAXUINT_PTR);
  int nStringLen;
  BOOL bStringStart=TRUE;

  //Expand environment strings
  nStringLen=ExpandEnvironmentStringsWide(wpString, NULL, 0);

  if (wszSource=(wchar_t *)GlobalAlloc(GPTR, nStringLen * sizeof(wchar_t)))
  {
    ExpandEnvironmentStringsWide(wpString, wszSource, nStringLen);

    //Expand plugin variables
    for (wpSource=wszSource; *wpSource && wpTarget < wpTargetMax;)
    {
      if (bStringStart && *wpSource == L'%')
      {
        if (*++wpSource == L'%')
        {
          ++wpSource;
          if (wszBuffer) *wpTarget=L'%';
          ++wpTarget;
        }
        else if (*wpSource == L'a' || *wpSource == L'A')
        {
          ++wpSource;
          wpTarget+=xstrcpynW(wszBuffer?wpTarget:NULL, wpExeDir, wpTargetMax - wpTarget) - !wszBuffer;
        }
      }
      else
      {
        if (*wpSource != L'\"' && *wpSource != L'\'' && *wpSource != L'`')
          bStringStart=FALSE;
        if (wszBuffer) *wpTarget=*wpSource;
        ++wpTarget;
        ++wpSource;
      }
    }
    if (wpTarget < wpTargetMax)
    {
      if (wszBuffer)
        *wpTarget=L'\0';
      else
        ++wpTarget;
    }
    GlobalFree((HGLOBAL)wszSource);
  }
  return (int)(wpTarget - wszBuffer);
}

int GetCurFile(wchar_t *wszFile, int nMaxFile)
{
  EDITINFO ei;

  if (SendMessage(hMainWnd, AKD_GETEDITINFO, (WPARAM)NULL, (LPARAM)&ei))
  {
    return (int)xstrcpynW(wszFile, ei.wszFile, nMaxFile) + 1;
  }
  wszFile[0]=L'\0';
  return 0;
}

INT_PTR GetEditText(HWND hWnd, wchar_t **wpText)
{
  GETTEXTRANGE gtr;
  INT_PTR nTextLen;

  gtr.cpMin=0;
  gtr.cpMax=-1;

  if (nTextLen=SendMessage(hMainWnd, AKD_GETTEXTRANGEW, (WPARAM)hWnd, (LPARAM)&gtr))
    *wpText=(wchar_t *)gtr.pText;
  else
    CopyWideStr(L"", -1, wpText);
  return nTextLen;
}

INT_PTR CopyWideStr(const wchar_t *wpSrc, INT_PTR nSrcLen, wchar_t **wppDst)
{
  wchar_t *wszDst=*wppDst;

  if (nSrcLen == -1)
    nSrcLen=xstrlenW(wpSrc);
  if (wszDst)
    FreeWideStr(&wszDst);
  if (wszDst=(wchar_t *)GlobalAlloc(GMEM_FIXED, (nSrcLen + 1) * sizeof(wchar_t)))
    xstrcpynW(wszDst, wpSrc, nSrcLen + 1);
  *wppDst=wszDst;
  return nSrcLen;
}

BOOL FreeWideStr(wchar_t **wppWideStr)
{
  if (wppWideStr && *wppWideStr && !GlobalFree((HGLOBAL)*wppWideStr))
  {
    *wppWideStr=NULL;
    return TRUE;
  }
  return FALSE;
}

void ShowStandardEditMenu(HWND hWnd, HMENU hMenu, BOOL bMouse)
{
  POINT pt;
  CHARRANGE64 cr;
  int nCmd;

  if (!bMouse && SendMessage(hWnd, AEM_GETCARETPOS, (WPARAM)&pt, 0))
  {
    pt.y+=(int)SendMessage(hWnd, AEM_GETCHARSIZE, AECS_HEIGHT, 0);
    ClientToScreen(hWnd, &pt);
  }
  else GetCursorPos(&pt);

  SendMessage(hWnd, EM_EXGETSEL64, 0, (LPARAM)&cr);
  EnableMenuItem(hMenu, IDM_EDIT_UNDO, SendMessage(hWnd, EM_CANUNDO, 0, 0)?MF_ENABLED:MF_GRAYED);
  EnableMenuItem(hMenu, IDM_EDIT_REDO, SendMessage(hWnd, EM_CANREDO, 0, 0)?MF_ENABLED:MF_GRAYED);
  EnableMenuItem(hMenu, IDM_EDIT_PASTE, SendMessage(hWnd, EM_CANPASTE, 0, 0)?MF_ENABLED:MF_GRAYED);
  EnableMenuItem(hMenu, IDM_EDIT_CUT, (cr.cpMin < cr.cpMax)?MF_ENABLED:MF_GRAYED);
  EnableMenuItem(hMenu, IDM_EDIT_CLEAR, (cr.cpMin < cr.cpMax)?MF_ENABLED:MF_GRAYED);
  EnableMenuItem(hMenu, IDM_EDIT_COPY, (cr.cpMin < cr.cpMax)?MF_ENABLED:MF_GRAYED);

  nCmd=TrackPopupMenu(hMenu, TPM_RETURNCMD|TPM_NONOTIFY|TPM_LEFTBUTTON|TPM_RIGHTBUTTON, pt.x, pt.y, 0, hWnd, NULL);

  if (nCmd == IDM_EDIT_UNDO)
    SendMessage(hWnd, EM_UNDO, 0, 0);
  else if (nCmd == IDM_EDIT_REDO)
    SendMessage(hWnd, EM_REDO, 0, 0);
  else if (nCmd == IDM_EDIT_CUT)
    SendMessage(hWnd, WM_CUT, 0, 0);
  else if (nCmd == IDM_EDIT_COPY)
    SendMessage(hWnd, WM_COPY, 0, 0);
  else if (nCmd == IDM_EDIT_PASTE)
    SendMessage(hWnd, WM_PASTE, 0, 0);
  else if (nCmd == IDM_EDIT_CLEAR)
    SendMessage(hWnd, WM_CLEAR, 0, 0);
  else if (nCmd == IDM_EDIT_SELECTALL)
    SendMessage(hWnd, EM_SETSEL, 0, -1);
}

DWORD ScrollCaret(HWND hWnd)
{
  AESCROLLTOPOINT stp;
  DWORD dwScrollResult;

  //Test scroll to caret
  stp.dwFlags=AESC_TEST|AESC_POINTCARET|AESC_OFFSETCHARX|AESC_OFFSETCHARY;
  stp.nOffsetX=1;
  stp.nOffsetY=0;
  dwScrollResult=(DWORD)SendMessage(hWnd, AEM_SCROLLTOPOINT, 0, (LPARAM)&stp);

  //Scroll to caret
  stp.dwFlags=AESC_POINTCARET;
  stp.nOffsetX=3;
  stp.nOffsetY=2;
  if (dwScrollResult & AECSE_SCROLLEDX)
    stp.dwFlags|=AESC_OFFSETRECTDIVX;
  if (dwScrollResult & AECSE_SCROLLEDY)
    stp.dwFlags|=AESC_OFFSETRECTDIVY;
  return (DWORD)SendMessage(hWnd, AEM_SCROLLTOPOINT, 0, (LPARAM)&stp);
}


//// Options

INT_PTR WideOption(HANDLE hOptions, const wchar_t *pOptionName, DWORD dwType, BYTE *lpData, DWORD dwData)
{
  PLUGINOPTIONW po;

  po.pOptionName=pOptionName;
  po.dwType=dwType;
  po.lpData=lpData;
  po.dwData=dwData;
  return SendMessage(hMainWnd, AKD_OPTIONW, (WPARAM)hOptions, (LPARAM)&po);
}

void ReadOptions(DWORD dwFlags)
{
  HANDLE hOptions;
  int nSize;

  if (hOptions=(HANDLE)SendMessage(hMainWnd, AKD_BEGINOPTIONSW, POB_READ, (LPARAM)wszPluginName))
  {
    if ((nSize=(int)WideOption(hOptions, L"ToolBarText", PO_BINARY, NULL, 0)) > 0)
    {
      if (wszToolBarText=(wchar_t *)GlobalAlloc(GMEM_FIXED, nSize))
      {
        WideOption(hOptions, L"ToolBarText", PO_BINARY, (LPBYTE)wszToolBarText, nSize);
      }
    }

    WideOption(hOptions, L"BigIcons", PO_DWORD, (LPBYTE)&nBigIcons, sizeof(DWORD));
    WideOption(hOptions, L"FlatButtons", PO_DWORD, (LPBYTE)&bFlatButtons, sizeof(DWORD));
    WideOption(hOptions, L"IconsBit", PO_DWORD, (LPBYTE)&nIconsBit, sizeof(DWORD));
    WideOption(hOptions, L"GrayedIcons", PO_DWORD, (LPBYTE)&nGrayedIcons, sizeof(DWORD));
    WideOption(hOptions, L"InactiveGray", PO_DWORD, (LPBYTE)&nInactiveGray, sizeof(DWORD));
    WideOption(hOptions, L"InactiveColor", PO_STRING, (LPBYTE)wszInactiveColor, sizeof(wszInactiveColor));
    ApplyInactiveColor();
    WideOption(hOptions, L"ToolbarSide", PO_DWORD, (LPBYTE)&nToolbarSide, sizeof(DWORD));
    WideOption(hOptions, L"SidePriority", PO_DWORD, (LPBYTE)&nSidePriority, sizeof(DWORD));
    WideOption(hOptions, L"ArrowOverlay", PO_DWORD, (LPBYTE)&nArrowOverlay, sizeof(DWORD));
    WideOption(hOptions, L"RowList", PO_STRING, (LPBYTE)wszRowList, MAX_PATH * sizeof(wchar_t));
    WideOption(hOptions, L"WindowRect", PO_BINARY, (LPBYTE)&rcMainCurrentDialog, sizeof(RECT));
    //Added: replaces the defaults only if the user has saved a list
    if (WideOption(hOptions, L"DlgBarItems", PO_BINARY, NULL, 0) == sizeof(DlgBarItems))
      WideOption(hOptions, L"DlgBarItems", PO_BINARY, (LPBYTE)DlgBarItems, sizeof(DlgBarItems));

    SendMessage(hMainWnd, AKD_ENDOPTIONS, (WPARAM)hOptions, 0);
  }

  //Default menus
  if (!wszToolBarText) wszToolBarText=GetDefaultMenu(STRID_DEFAULTMENU);
}

void SaveOptions(DWORD dwFlags)
{
  HANDLE hOptions;

  if (hOptions=(HANDLE)SendMessage(hMainWnd, AKD_BEGINOPTIONSW, POB_SAVE, (LPARAM)wszPluginName))
  {
    if (dwFlags & OF_LISTTEXT)
    {
      WideOption(hOptions, L"ToolBarText", PO_BINARY, (LPBYTE)wszToolBarText, ((int)xstrlenW(wszToolBarText) + 1) * sizeof(wchar_t));
    }
    if (dwFlags & OF_SETTINGS)
    {
      WideOption(hOptions, L"BigIcons", PO_DWORD, (LPBYTE)&nBigIcons, sizeof(DWORD));
      WideOption(hOptions, L"FlatButtons", PO_DWORD, (LPBYTE)&bFlatButtons, sizeof(DWORD));
      WideOption(hOptions, L"IconsBit", PO_DWORD, (LPBYTE)&nIconsBit, sizeof(DWORD));
      WideOption(hOptions, L"GrayedIcons", PO_DWORD, (LPBYTE)&nGrayedIcons, sizeof(DWORD));
      if (nInactiveGray >= 0)
        WideOption(hOptions, L"InactiveGray", PO_DWORD, (LPBYTE)&nInactiveGray, sizeof(DWORD));
      if (wszInactiveColor[0])
        WideOption(hOptions, L"InactiveColor", PO_STRING, (LPBYTE)wszInactiveColor, ((int)xstrlenW(wszInactiveColor) + 1) * sizeof(wchar_t));
      WideOption(hOptions, L"ToolbarSide", PO_DWORD, (LPBYTE)&nToolbarSide, sizeof(DWORD));
      WideOption(hOptions, L"SidePriority", PO_DWORD, (LPBYTE)&nSidePriority, sizeof(DWORD));
      WideOption(hOptions, L"ArrowOverlay", PO_DWORD, (LPBYTE)&nArrowOverlay, sizeof(DWORD));
      WideOption(hOptions, L"RowList", PO_STRING, (LPBYTE)wszRowList, ((int)xstrlenW(wszRowList) + 1) * sizeof(wchar_t));
    }
    if (dwFlags & OF_DLGBAR)
    {
      WideOption(hOptions, L"DlgBarItems", PO_BINARY, (LPBYTE)DlgBarItems, sizeof(DlgBarItems));
    }
    if (dwFlags & OF_RECT)
    {
      WideOption(hOptions, L"WindowRect", PO_BINARY, (LPBYTE)&rcMainCurrentDialog, sizeof(RECT));
    }

    SendMessage(hMainWnd, AKD_ENDOPTIONS, (WPARAM)hOptions, 0);
  }
}

wchar_t* GetDefaultMenu(int nStringID)
{
  wchar_t *wszMenuText;
  DWORD dwSize;

  dwSize=(DWORD)xprintfW(NULL, L"%s", GetLangStringW(wLangModule, nStringID));
  if (wszMenuText=(wchar_t *)GlobalAlloc(GMEM_FIXED, dwSize * sizeof(wchar_t)))
    xprintfW(wszMenuText, L"%s", GetLangStringW(wLangModule, nStringID));
  return wszMenuText;
}

const char* GetLangStringA(LANGID wLangID, int nStringID)
{
  static char szStringBuf[MAX_PATH];

  WideCharToMultiByte(CP_ACP, 0, GetLangStringW(wLangID, nStringID), -1, szStringBuf, MAX_PATH, NULL, NULL);
  return szStringBuf;
}

const wchar_t* GetLangStringW(LANGID wLangID, int nStringID)
{
  if (wLangID == LANG_RUSSIAN)
  {
    if (nStringID == STRID_SETUP)
      return L"\x041D\x0430\x0441\x0442\x0440\x043E\x0438\x0442\x044C\x002E\x002E\x002E";
    if (nStringID == STRID_AUTOLOAD)
      return L"\x0022\x0025\x0073\x0022\x0020\x043D\x0435\x0020\x043F\x043E\x0434\x0434\x0435\x0440\x0436\x0438\x0432\x0430\x0435\x0442\x0020\x0430\x0432\x0442\x043E\x0437\x0430\x0433\x0440\x0443\x0437\x043A\x0443\x0020\x0028\x0022\x002B\x0022\x0020\x043F\x0435\x0440\x0435\x0434\x0020\x0022\x0043\x0061\x006C\x006C\x0022\x0029\x002E";
    if (nStringID == STRID_BIGICONS)
      return L"\x0411\x043E\x043B\x044C\x0448\x0438\x0435\x0020\x0438\x043A\x043E\x043D\x043A\x0438";
    if (nStringID == STRID_FLATBUTTONS)
      return L"\x041F\x043B\x043E\x0441\x043A\x0438\x0435\x0020\x043A\x043D\x043E\x043F\x043A\x0438";
    if (nStringID == STRID_16BIT)
      return L"\x0031\x0036\x002D\x0431\x0438\x0442";
    if (nStringID == STRID_32BIT)
      return L"\x0033\x0032\x002D\x0431\x0438\x0442\x0430";
    if (nStringID == STRID_SIDE)
      return L"\x0421\x0442\x043E\x0440\x043E\x043D\x0430";
    if (nStringID == STRID_ROWS)
      return L"\x0420\x044F\x0434\x044B (1,2...)";
    if (nStringID == STRID_PARSEMSG_UNKNOWNSPECIAL)
      return L"\x041D\x0435\x0438\x0437\x0432\x0435\x0441\x0442\x043D\x044B\x0439\x0020\x0441\x043F\x0435\x0446\x0438\x0430\x043B\x044C\x043D\x044B\x0439\x0020\x043F\x0443\x043D\x043A\x0442 \"%s\".";
    if (nStringID == STRID_PARSEMSG_UNKNOWNMETHOD)
      return L"\x041D\x0435\x0438\x0437\x0432\x0435\x0441\x0442\x043D\x044B\x0439\x0020\x043C\x0435\x0442\x043E\x0434 \"%0.s%s\".";
    if (nStringID == STRID_PARSEMSG_METHODALREADYDEFINED)
      return L"\x041C\x0435\x0442\x043E\x0434\x0020\x0443\x0436\x0435\x0020\x043D\x0430\x0437\x043D\x0430\x0447\x0435\x043D\x002E";
    if (nStringID == STRID_PARSEMSG_NOMETHOD)
      return L"\x042D\x043B\x0435\x043C\x0435\x043D\x0442\x0020\x043D\x0435\x0020\x0438\x0441\x043F\x043E\x043B\x044C\x0437\x0443\x0435\x0442\x0020\x043C\x0435\x0442\x043E\x0434\x0430\x0020\x0434\x043B\x044F\x0020\x0432\x044B\x043F\x043E\x043B\x043D\x0435\x043D\x0438\x044F\x002E";
    if (nStringID == STRID_PARSEMSG_WRONGPARAMCOUNT)
      return L"\x041D\x0435\x0432\x0435\x0440\x043D\x043E\x0435\x0020\x043A\x043E\x043B\x0438\x0447\x0435\x0441\x0442\x0432\x043E\x0020\x043F\x0430\x0440\x0430\x043C\x0435\x0442\x0440\x043E\x0432\x002E";
    if (nStringID == STRID_PARSEMSG_NOOPENSET)
      return L"\x041D\x0435\x0442\x0020\x043E\x0442\x043A\x0440\x044B\x0432\x0430\x044E\x0449\x0435\x0433\x043E SET().";
    if (nStringID == STRID_PARSEMSG_NOCOMMA)
      return L"\x041D\x0435\x0442\x0020\x0437\x0430\x043F\x044F\x0442\x043E\x0439 \",\".";
    if (nStringID == STRID_PARSEMSG_NOCLOSEPARENTHESIS)
      return L"\x041D\x0435\x0442\x0020\x0437\x0430\x043A\x0440\x044B\x0432\x0430\x044E\x0449\x0435\x0439\x0020\x0441\x043A\x043E\x0431\x043A\x0438 \")\".";
    if (nStringID == STRID_PARSEMSG_NOEOL)
      return L"\x041E\x0436\x0438\x0434\x0430\x0435\x0442\x0441\x044F\x0020\x043A\x043E\x043D\x0435\x0446\x0020\x0441\x0442\x0440\x043E\x043A\x0438.";
    if (nStringID == STRID_IF_NOCOMMA)
      return L"If: \x043D\x0435\x0442\x0020\x0437\x0430\x043F\x044F\x0442\x043E\x0439 \",\".";
    if (nStringID == STRID_IF_NOCLOSEPARENTHESIS)
      return L"If: \x043D\x0435\x0442\x0020\x0437\x0430\x043A\x0440\x044B\x0432\x0430\x044E\x0449\x0435\x0439\x0020\x0441\x043A\x043E\x0431\x043A\x0438 \")\".";
    if (nStringID == STRID_IF_UNKNOWNOPERATOR)
      return L"If: \x043D\x0435\x0438\x0437\x0432\x0435\x0441\x0442\x043D\x044B\x0439\x0020\x043E\x043F\x0435\x0440\x0430\x0442\x043E\x0440";
    if (nStringID == STRID_IF_UNKNOWNMETHOD)
      return L"If: \x043D\x0435\x0438\x0437\x0432\x0435\x0441\x0442\x043D\x044B\x0439\x0020\x043C\x0435\x0442\x043E\x0434.";
    if (nStringID == STRID_IF_CALLERROR)
      return L"If: \x043E\x0448\x0438\x0431\x043A\x0430\x0020\x0432\x044B\x0437\x043E\x0432\x0430.";
    if (nStringID == STRID_IF_NOFALSE)
      return L"If: \x043E\x0442\x0441\x0443\x0442\x0441\x0442\x0432\x0443\x0435\x0442 \":\".";
    if (nStringID == STRID_IF_FOCUSCHANGED)
      return L"If: SET(128) \x0438\x0437\x043C\x0435\x043D\x0438\x043B\x0020\x0444\x043E\x043A\x0443\x0441\x0020\x043E\x043A\x043D\x0430.";
    if (nStringID == STRID_IF_WRONGPARAMCOUNT)
      return L"If: \x043D\x0435\x0432\x0435\x0440\x043D\x043E\x0435\x0020\x043A\x043E\x043B\x0438\x0447\x0435\x0441\x0442\x0432\x043E\x0020\x043F\x0430\x0440\x0430\x043C\x0435\x0442\x0440\x043E\x0432.";
    if (nStringID == STRID_IF_SCRIPTDENIED)
      return L"If: \x0432\x044B\x0437\x043E\x0432\x0020\x0441\x043A\x0440\x0438\x043F\x0442\x0430\x0020\x0437\x0430\x043F\x0440\x0435\x0449\x0451\x043D\x0020\x0432 SET(128, If(...)).";
    if (nStringID == STRID_PLUGIN)
      return L"%s \x043F\x043B\x0430\x0433\x0438\x043D";
    if (nStringID == STRID_OK)
      return L"\x004F\x004B";
    if (nStringID == STRID_CANCEL)
      return L"\x041E\x0442\x043C\x0435\x043D\x0430";

    //File menu
    if (nStringID == STRID_DEFAULTMENU)
      return L"\
\"\" Command(4101) Icon(0)\r\
\"\" Command(4102) Icon(1)\r\
\"\" Command(4103) Icon(2)\r\
\"\" Command(4104) Icon(3)\r\
SEPARATOR1\r\
\"\" Command(4105) Icon(4)\r\
\"\" Command(4106) Icon(5)\r\
SET(1)\r\
    # MDI/PMDI\r\
    \"\" Command(4110) Icon(32)\r\
    \"\" Command(4111) Icon(33)\r\
UNSET(1)\r\
SEPARATOR1\r\
\"\" Command(4108) Icon(6)\r\
\"\" Command(4114) Icon(21)\r\
SEPARATOR1\r\
" L"\
\"\" Command(4153) Icon(7)\r\
\"\" Command(4154) Icon(8)\r\
\"\" Command(4155) Icon(9)\r\
\"\" Command(4156) Icon(25)\r\
SEPARATOR1\r\
\"\" Command(4151) Icon(10)\r\
\"\" Command(4152) Icon(11)\r\
SEPARATOR1\r\
\"\" Command(4158) Icon(12)\r\
\"\" Command(4161) Icon(13)\r\
\"\" Command(4163) Icon(14)\r\
\"\" Command(4183) Icon(26)\r\
SEPARATOR1\r\
" L"\
\"\" Command(4201) Icon(27)\r\
-\"\x0423\x0432\x0435\x043B\x0438\x0447\x0438\x0442\x044C\x0020\x0448\x0440\x0438\x0444\x0442\" Command(4204) Icon(28)\r\
-\"\x0423\x043C\x0435\x043D\x044C\x0448\x0438\x0442\x044C\x0020\x0448\x0440\x0438\x0444\x0442\" Command(4205) Icon(29)\r\
\"\" Command(4202) Icon(30)\r\
SEPARATOR1\r\
\"\" Command(4216) Icon(20)\r\
\"\" Command(4209) Icon(16)\r\
\"\x0420\x0430\x0437\x0434\x0435\x043B\x0438\x0442\x044C\x0020\x043D\x0430\x0020\x0034\x0020\x0447\x0430\x0441\x0442\x0438\" Command(4212) Icon(22)\r\
\"\x0420\x0430\x0437\x0434\x0435\x043B\x0438\x0442\x044C\x0020\x0432\x0435\x0440\x0442\x0438\x043A\x0430\x043B\x044C\x043D\x043E\" Command(4213) Icon(23)\r\
\"\x0420\x0430\x0437\x0434\x0435\x043B\x0438\x0442\x044C\x0020\x0433\x043E\x0440\x0438\x0437\x043E\x043D\x0442\x0430\x043B\x044C\x043D\x043E\" Command(4214) Icon(24)\r\
\"\" Command(4210) Icon(15)\r\
SEPARATOR1\r\
" L"\
\"\" Command(4251) Icon(17)\r\
\"\" Command(4259) Icon(18)\r\
\"\" Command(4260) Icon(19)\r\
SEPARATOR1\r\
" L"\
\"\x0417\x0430\x043F\x0443\x0441\x0442\x0438\x0442\x044C\x0020\x0431\x043B\x043E\x043A\x043D\x043E\x0442\" Exec(\"notepad.exe\") Icon(\"notepad.exe\")\r\
SET(32, \"%a\\AkelFiles\\AkelUpdater.exe\")\r\
    \"\x0417\x0430\x043F\x0443\x0441\x0442\x0438\x0442\x044C\x0020\x043E\x0431\x043D\x043E\x0432\x043B\x0435\x043D\x0438\x0435\" Exec(\"%a\\AkelFiles\\AkelUpdater.exe\") Icon(\"%a\\AkelFiles\\AkelUpdater.exe\")\r\
UNSET(32)\r\
" L"\
\r\
SEPARATOR1\r\
BREAK\r\
\"\x0413\x043B\x0430\x0432\x043D\x043E\x0435\x0020\x043C\x0435\x043D\x044E\" Call(\"ContextMenu::Show\", 2, \"%bl\", \"%bb\") Icon(38)\r\
SEPARATOR1\r\
" L"\
SET(32, \"%a\\AkelFiles\\Plugs\\Coder.dll\")\r\
    \"\x041F\x0440\x043E\x0433\x0440\x0430\x043C\x043C\x0438\x0440\x043E\x0432\x0430\x043D\x0438\x0435\" Menu(\"CODER\") Icon(\"%a\\AkelFiles\\Plugs\\Coder.dll\", 12)\r\
    \"\x041E\x0442\x043C\x0435\x0442\x0438\x0442\x044C\" Menu(\"MARK\") Icon(\"%a\\AkelFiles\\Plugs\\Coder.dll\", 7)\r\
    \"\x0421\x0438\x043D\x0442\x0430\x043A\x0441\x0438\x0447\x0435\x0441\x043A\x0430\x044F\x0020\x0442\x0435\x043C\x0430\" Menu(\"SYNTAXTHEME\") Icon(\"%a\\AkelFiles\\Plugs\\Coder.dll\", 4)\r\
    \"\x0426\x0432\x0435\x0442\x043E\x0432\x0430\x044F\x0020\x0442\x0435\x043C\x0430\" Menu(\"COLORTHEME\") Icon(\"%a\\AkelFiles\\Plugs\\Coder.dll\", 5)\r\
    \"\x041F\x0430\x043D\x0435\x043B\x044C CodeFold\" Call(\"Coder::CodeFold\", 1) Icon(\"%a\\AkelFiles\\Plugs\\Coder.dll\", 3)\r\
UNSET(32)\r\
SEPARATOR1\r\
" L"\
SET(32, \"%a\\AkelFiles\\Plugs\\XBrackets.dll\")\r\
    \"\x041F\x0430\x0440\x043D\x044B\x0435\x0020\x0441\x043A\x043E\x0431\x043A\x0438\" +Call(\"XBrackets::Main\") Menu(\"XBRACKETS\") Icon(\"%a\\AkelFiles\\Plugs\\XBrackets.dll\", 0)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\SpellCheck.dll\")\r\
    \"\x041F\x0440\x043E\x0432\x0435\x0440\x043A\x0430\x0020\x043E\x0440\x0444\x043E\x0433\x0440\x0430\x0444\x0438\x0438\" +Call(\"SpellCheck::Background\") Menu(\"SPELLCHECK\") Icon(35)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\SpecialChar.dll\")\r\
    \"\x0421\x043F\x0435\x0446\x0438\x0430\x043B\x044C\x043D\x044B\x0435\x0020\x0441\x0438\x043C\x0432\x043E\x043B\x044B\" +Call(\"SpecialChar::Main\") Menu(\"SPECIALCHAR\") Icon(\"%a\\AkelFiles\\Plugs\\SpecialChar.dll\", 0)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\LineBoard.dll\")\r\
    \"\x041D\x043E\x043C\x0435\x0440\x0430\x0020\x0441\x0442\x0440\x043E\x043A\x002C\x0020\x0437\x0430\x043A\x043B\x0430\x0434\x043A\x0438\" +Call(\"LineBoard::Main\") Menu(\"LINEBOARD\") Icon(\"%a\\AkelFiles\\Plugs\\LineBoard.dll\", 0)\r\
UNSET(32)\r\
SEPARATOR1\r\
" L"\
SET(32, \"%a\\AkelFiles\\Plugs\\Clipboard.dll\")\r\
    \"\x0411\x0443\x0444\x0435\x0440\x0020\x043E\x0431\x043C\x0435\x043D\x0430\" Menu(\"CLIPBOARD\") Icon(\"%a\\AkelFiles\\Plugs\\Clipboard.dll\", 0)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\SaveFile.dll\")\r\
    \"\x0421\x043E\x0445\x0440\x0430\x043D\x0435\x043D\x0438\x0435\x0020\x0444\x0430\x0439\x043B\x0430\" Menu(\"SAVEFILE\") Icon(\"%a\\AkelFiles\\Plugs\\SaveFile.dll\", 0)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\Log.dll\")\r\
    \"\x041F\x0440\x043E\x0441\x043C\x043E\x0442\x0440\x0020\x043B\x043E\x0433\x0430\" Call(\"Log::Watch\") Menu(\"LOG\") Icon(\"%a\\AkelFiles\\Plugs\\Log.dll\", 0)\r\
UNSET(32)\r\
SEPARATOR1\r\
" L"\
SET(32, \"%a\\AkelFiles\\Plugs\\Explorer.dll\")\r\
    \"\x041F\x0430\x043D\x0435\x043B\x044C\x0020\x043F\x0440\x043E\x0432\x043E\x0434\x043D\x0438\x043A\x0430\" +Call(\"Explorer::Main\") Menu(\"EXPLORE\") Icon(\"%a\\AkelFiles\\Plugs\\Explorer.dll\", 0)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\QSearch.dll\")\r\
    \"\x041F\x0430\x043D\x0435\x043B\x044C\x0020\x043F\x043E\x0438\x0441\x043A\x0430\" +Call(\"QSearch::QSearch\") Menu(\"QSEARCH\") Icon(\"%a\\AkelFiles\\Plugs\\QSearch.dll\", 0)\r\
UNSET(32)\r\
SEPARATOR1\r\
" L"\
SET(32, \"%a\\AkelFiles\\Plugs\\Macros.dll\")\r\
    -\"\x041C\x0430\x043A\x0440\x043E\x0441\x044B...\" Call(\"Macros::Main\") Icon(\"%a\\AkelFiles\\Plugs\\Macros.dll\", 0)\r\
    \"\x0417\x0430\x043F\x0438\x0441\x0430\x0442\x044C\" Call(\"Macros::Main\", 2, \"%m\", \"%i\") Icon(\"%a\\AkelFiles\\Plugs\\Macros.dll\", 1)\r\
    \"\x0412\x043E\x0441\x043F\x0440\x043E\x0438\x0437\x0432\x0435\x0441\x0442\x0438\x0020\x043E\x0434\x0438\x043D\x0020\x0440\x0430\x0437\" Call(\"Macros::Main\", 1, \"\", 1) Icon(\"%a\\AkelFiles\\Plugs\\Macros.dll\", 3)\r\
    \"\x0412\x043E\x0441\x043F\x0440\x043E\x0438\x0437\x0432\x0435\x0441\x0442\x0438\x0020\x0434\x043E\x0020\x043A\x043E\x043D\x0446\x0430\" Call(\"Macros::Main\", 3, \"%m\", \"%i\") Icon(\"%a\\AkelFiles\\Plugs\\Macros.dll\", 4)\r\
UNSET(32)\r\
SEPARATOR1\r\
" L"\
SET(32, \"%a\\AkelFiles\\Plugs\\Scripts.dll\")\r\
    -\"\x0421\x043A\x0440\x0438\x043F\x0442\x044B...\" +Call(\"Scripts::Main\") Menu(\"SCRIPTS\") Icon(\"%a\\AkelFiles\\Plugs\\Scripts.dll\", 0)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\RecentFiles.dll\")\r\
    -\"\x041F\x043E\x0441\x043B\x0435\x0434\x043D\x0438\x0435\x0020\x0444\x0430\x0439\x043B\x044B...\" Call(\"RecentFiles::Manage\") Icon(\"%a\\AkelFiles\\Plugs\\RecentFiles.dll\", 0)\r\
UNSET(32)\r\
SET(1)\r\
    # MDI/PMDI\r\
    SET(32, \"%a\\AkelFiles\\Plugs\\Sessions.dll\")\r\
        -\"\x0421\x0435\x0441\x0441\x0438\x0438...\" Call(\"Sessions::Main\") Menu(\"SESSIONS\") Icon(\"%a\\AkelFiles\\Plugs\\Sessions.dll\", 0)\r\
    UNSET(32)\r\
UNSET(1)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\Templates.dll\")\r\
    -\"\x0428\x0430\x0431\x043B\x043E\x043D\x044B...\" Call(\"Templates::Open\") Menu(\"TEMPLATES\") Icon(37)\r\
UNSET(32)\r\
SEPARATOR1\r\
" L"\
SET(32, \"%a\\AkelFiles\\Plugs\\Format.dll\")\r\
    \"\x0421\x043E\x0440\x0442\x0438\x0440\x043E\x0432\x0430\x0442\x044C\x0020\x0441\x0442\x0440\x043E\x043A\x0438\x0020\x043F\x043E\x0020\x0432\x043E\x0437\x0440\x0430\x0441\x0442\x0430\x043D\x0438\x044E\" Call(\"Format::LineSortStrAsc\") Menu(\"FORMAT\") Icon(\"%a\\AkelFiles\\Plugs\\Format.dll\", 0)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\Scroll.dll\")\r\
    \"\x0412\x0435\x0440\x0442\x0438\x043A\x0430\x043B\x044C\x043D\x0430\x044F\x0020\x0441\x0438\x043D\x0445\x0440\x043E\x043D\x0438\x0437\x0430\x0446\x0438\x044F\" Call(\"Scroll::SyncVert\") Menu(\"SCROLL\") Icon(\"%a\\AkelFiles\\Plugs\\Scroll.dll\", 1)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\HexSel.dll\")\r\
    \"Hex \x043A\x043E\x0434\" +Call(\"HexSel::Main\") Icon(\"%a\\AkelFiles\\Plugs\\HexSel.dll\", 0)\r\
UNSET(32)\r\
SEPARATOR1\r\
" L"\
SET(32, \"%a\\AkelFiles\\Plugs\\Hotkeys.dll\")\r\
    -\"\x0413\x043E\x0440\x044F\x0447\x0438\x0435\x0020\x043A\x043B\x0430\x0432\x0438\x0448\x0438...\" +Call(\"Hotkeys::Main\") Menu(\"HOTKEYS\") Icon(\"%a\\AkelFiles\\Plugs\\Hotkeys.dll\", 0)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\MinimizeToTray.dll\")\r\
    -\"\x0421\x0432\x0435\x0440\x043D\x0443\x0442\x044C\x0020\x0432\x0020\x0442\x0440\x0435\x0439\" Call(\"MinimizeToTray::Now\") Menu(\"MINIMIZETOTRAY\") Icon(\"%a\\AkelFiles\\Plugs\\MinimizeToTray.dll\", 0)\r\
UNSET(32)\r\
SEPARATOR1\r\
" L"\
SET(32, \"%a\\AkelFiles\\Plugs\\Sounds.dll\")\r\
    \"\x0417\x0432\x0443\x043A\x043E\x0432\x043E\x0439\x0020\x043D\x0430\x0431\x043E\x0440\x0020\x0442\x0435\x043A\x0441\x0442\x0430\" +Call(\"Sounds::Main\") Menu(\"SOUNDS\") Icon(\"%a\\AkelFiles\\Plugs\\Sounds.dll\", 0)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\Speech.dll\")\r\
    \"\x041C\x0430\x0448\x0438\x043D\x043D\x043E\x0435\x0020\x0447\x0442\x0435\x043D\x0438\x0435\x0020\x0442\x0435\x043A\x0441\x0442\x0430\" +Call(\"Speech::Main\") Icon(\"%a\\AkelFiles\\Plugs\\Speech.dll\", 0)\r\
UNSET(32)\r\
SEPARATOR1\r";

  }
  else
  {
    if (nStringID == STRID_SETUP)
      return L"Customize...";
    if (nStringID == STRID_AUTOLOAD)
      return L"\"%s\" doesn't support autoload (\"+\" before \"Call\").";
    if (nStringID == STRID_BIGICONS)
      return L"Big icons";
    if (nStringID == STRID_FLATBUTTONS)
      return L"Flat buttons";
    if (nStringID == STRID_16BIT)
      return L"16-bit";
    if (nStringID == STRID_32BIT)
      return L"32-bit";
    if (nStringID == STRID_SIDE)
      return L"Side";
    if (nStringID == STRID_ROWS)
      return L"Rows (1,2...)";
    if (nStringID == STRID_PARSEMSG_UNKNOWNSPECIAL)
      return L"Unknown special item \"%s\".";
    if (nStringID == STRID_PARSEMSG_UNKNOWNMETHOD)
      return L"Unknown method \"%0.s%s\".";
    if (nStringID == STRID_PARSEMSG_METHODALREADYDEFINED)
      return L"Method already defined.";
    if (nStringID == STRID_PARSEMSG_NOMETHOD)
      return L"The element does not use method for execution.";
    if (nStringID == STRID_PARSEMSG_WRONGPARAMCOUNT)
      return L"Wrong number of parameters.";
    if (nStringID == STRID_PARSEMSG_NOOPENSET)
      return L"No opening SET().";
    if (nStringID == STRID_PARSEMSG_NOCOMMA)
      return L"No comma \",\".";
    if (nStringID == STRID_PARSEMSG_NOCLOSEPARENTHESIS)
      return L"No close parenthesis \")\".";
    if (nStringID == STRID_PARSEMSG_NOEOL)
      return L"End of line expected.";
    if (nStringID == STRID_IF_NOCOMMA)
      return L"If: no comma \",\".";
    if (nStringID == STRID_IF_NOCLOSEPARENTHESIS)
      return L"If: no close parenthesis \")\".";
    if (nStringID == STRID_IF_UNKNOWNOPERATOR)
      return L"If: unknown operator.";
    if (nStringID == STRID_IF_UNKNOWNMETHOD)
      return L"If: unknown method.";
    if (nStringID == STRID_IF_CALLERROR)
      return L"If: call error.";
    if (nStringID == STRID_IF_NOFALSE)
      return L"If: missing \":\".";
    if (nStringID == STRID_IF_FOCUSCHANGED)
      return L"If: SET(128) changed window focus.";
    if (nStringID == STRID_IF_WRONGPARAMCOUNT)
      return L"If: wrong number of parameters.";
    if (nStringID == STRID_IF_SCRIPTDENIED)
      return L"If: script execution in SET(128, If(...)) is denied.";
    if (nStringID == STRID_PLUGIN)
      return L"%s plugin";
    if (nStringID == STRID_OK)
      return L"OK";
    if (nStringID == STRID_CANCEL)
      return L"Cancel";

    //File menu
    if (nStringID == STRID_DEFAULTMENU)
      return L"\
\"\" Command(4101) Icon(0)\r\
\"\" Command(4102) Icon(1)\r\
\"\" Command(4103) Icon(2)\r\
\"\" Command(4104) Icon(3)\r\
SEPARATOR1\r\
\"\" Command(4105) Icon(4)\r\
\"\" Command(4106) Icon(5)\r\
SET(1)\r\
    # MDI/PMDI\r\
    \"\" Command(4110) Icon(32)\r\
    \"\" Command(4111) Icon(33)\r\
UNSET(1)\r\
SEPARATOR1\r\
\"\" Command(4108) Icon(6)\r\
\"\" Command(4114) Icon(21)\r\
SEPARATOR1\r\
" L"\
\"\" Command(4153) Icon(7)\r\
\"\" Command(4154) Icon(8)\r\
\"\" Command(4155) Icon(9)\r\
\"\" Command(4156) Icon(25)\r\
SEPARATOR1\r\
\"\" Command(4151) Icon(10)\r\
\"\" Command(4152) Icon(11)\r\
SEPARATOR1\r\
\"\" Command(4158) Icon(12)\r\
\"\" Command(4161) Icon(13)\r\
\"\" Command(4163) Icon(14)\r\
\"\" Command(4183) Icon(26)\r\
SEPARATOR1\r\
" L"\
\"\" Command(4201) Icon(27)\r\
-\"Increase font\" Command(4204) Icon(28)\r\
-\"Decrease font\" Command(4205) Icon(29)\r\
\"\" Command(4202) Icon(30)\r\
SEPARATOR1\r\
\"\" Command(4216) Icon(20)\r\
\"\" Command(4209) Icon(16)\r\
\"Split into four panes\" Command(4212) Icon(22)\r\
\"Split vertically\" Command(4213) Icon(23)\r\
\"Split horizontally\" Command(4214) Icon(24)\r\
\"\" Command(4210) Icon(15)\r\
SEPARATOR1\r\
" L"\
\"\" Command(4251) Icon(17)\r\
\"\" Command(4259) Icon(18)\r\
\"\" Command(4260) Icon(19)\r\
SEPARATOR1\r\
" L"\
\"Run Notepad\" Exec(\"notepad.exe\") Icon(\"notepad.exe\")\r\
SET(32, \"%a\\AkelFiles\\AkelUpdater.exe\")\r\
    \"Run AkelUpdater\" Exec(\"%a\\AkelFiles\\AkelUpdater.exe\") Icon(\"%a\\AkelFiles\\AkelUpdater.exe\")\r\
UNSET(32)\r\
" L"\
\r\
SEPARATOR1\r\
BREAK\r\
\"Main menu\" Call(\"ContextMenu::Show\", 2, \"%bl\", \"%bb\") Icon(38)\r\
SEPARATOR1\r\
" L"\
SET(32, \"%a\\AkelFiles\\Plugs\\Coder.dll\")\r\
    \"Programming\" Menu(\"CODER\") Icon(\"%a\\AkelFiles\\Plugs\\Coder.dll\", 12)\r\
    \"Mark\" Menu(\"MARK\") Icon(\"%a\\AkelFiles\\Plugs\\Coder.dll\", 7)\r\
    \"Syntax theme\" Menu(\"SYNTAXTHEME\") Icon(\"%a\\AkelFiles\\Plugs\\Coder.dll\", 4)\r\
    \"Color theme\" Menu(\"COLORTHEME\") Icon(\"%a\\AkelFiles\\Plugs\\Coder.dll\", 5)\r\
    \"CodeFold panel\" Call(\"Coder::CodeFold\", 1) Icon(\"%a\\AkelFiles\\Plugs\\Coder.dll\", 3)\r\
UNSET(32)\r\
SEPARATOR1\r\
" L"\
SET(32, \"%a\\AkelFiles\\Plugs\\XBrackets.dll\")\r\
    \"Brackets\" +Call(\"XBrackets::Main\") Menu(\"XBRACKETS\") Icon(\"%a\\AkelFiles\\Plugs\\XBrackets.dll\", 0)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\SpellCheck.dll\")\r\
    \"Spell check\" +Call(\"SpellCheck::Background\") Menu(\"SPELLCHECK\") Icon(35)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\SpecialChar.dll\")\r\
    \"Special characters\" +Call(\"SpecialChar::Main\") Menu(\"SPECIALCHAR\") Icon(\"%a\\AkelFiles\\Plugs\\SpecialChar.dll\", 0)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\LineBoard.dll\")\r\
    \"Line numbers, bookmarks\" +Call(\"LineBoard::Main\") Menu(\"LINEBOARD\") Icon(\"%a\\AkelFiles\\Plugs\\LineBoard.dll\", 0)\r\
UNSET(32)\r\
SEPARATOR1\r\
" L"\
SET(32, \"%a\\AkelFiles\\Plugs\\Clipboard.dll\")\r\
    \"Clipboard\" Menu(\"CLIPBOARD\") Icon(\"%a\\AkelFiles\\Plugs\\Clipboard.dll\", 0)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\SaveFile.dll\")\r\
    \"File saving\" Menu(\"SAVEFILE\") Icon(\"%a\\AkelFiles\\Plugs\\SaveFile.dll\", 0)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\Log.dll\")\r\
    \"Log view\" Call(\"Log::Watch\") Menu(\"LOG\") Icon(\"%a\\AkelFiles\\Plugs\\Log.dll\", 0)\r\
UNSET(32)\r\
SEPARATOR1\r\
" L"\
SET(32, \"%a\\AkelFiles\\Plugs\\Explorer.dll\")\r\
    \"Explorer panel\" +Call(\"Explorer::Main\") Menu(\"EXPLORE\") Icon(\"%a\\AkelFiles\\Plugs\\Explorer.dll\", 0)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\QSearch.dll\")\r\
    \"Search panel\" +Call(\"QSearch::QSearch\") Menu(\"QSEARCH\") Icon(\"%a\\AkelFiles\\Plugs\\QSearch.dll\", 0)\r\
UNSET(32)\r\
SEPARATOR1\r\
" L"\
SET(32, \"%a\\AkelFiles\\Plugs\\Macros.dll\")\r\
    -\"Macros...\" Call(\"Macros::Main\") Icon(\"%a\\AkelFiles\\Plugs\\Macros.dll\", 0)\r\
    \"Record\" Call(\"Macros::Main\", 2, \"%m\", \"%i\") Icon(\"%a\\AkelFiles\\Plugs\\Macros.dll\", 1)\r\
    \"Play once\" Call(\"Macros::Main\", 1, \"\", 1) Icon(\"%a\\AkelFiles\\Plugs\\Macros.dll\", 3)\r\
    \"Play to the end\" Call(\"Macros::Main\", 3, \"%m\", \"%i\") Icon(\"%a\\AkelFiles\\Plugs\\Macros.dll\", 4)\r\
UNSET(32)\r\
SEPARATOR1\r\
" L"\
SET(32, \"%a\\AkelFiles\\Plugs\\Scripts.dll\")\r\
    -\"Scripts...\" +Call(\"Scripts::Main\") Menu(\"SCRIPTS\") Icon(\"%a\\AkelFiles\\Plugs\\Scripts.dll\", 0)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\RecentFiles.dll\")\r\
   -\"Recent files...\" Call(\"RecentFiles::Manage\") Icon(\"%a\\AkelFiles\\Plugs\\RecentFiles.dll\", 0)\r\
UNSET(32)\r\
SET(1)\r\
    # MDI/PMDI\r\
    SET(32, \"%a\\AkelFiles\\Plugs\\Sessions.dll\")\r\
        -\"Sessions...\" Call(\"Sessions::Main\") Menu(\"SESSIONS\") Icon(\"%a\\AkelFiles\\Plugs\\Sessions.dll\", 0)\r\
    UNSET(32)\r\
UNSET(1)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\Templates.dll\")\r\
    -\"Templates...\" Call(\"Templates::Open\") Menu(\"TEMPLATES\") Icon(37)\r\
UNSET(32)\r\
SEPARATOR1\r\
" L"\
SET(32, \"%a\\AkelFiles\\Plugs\\Format.dll\")\r\
    \"Sort lines by string ascending\" Call(\"Format::LineSortStrAsc\") Menu(\"FORMAT\") Icon(\"%a\\AkelFiles\\Plugs\\Format.dll\", 0)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\Scroll.dll\")\r\
    \"Vertical synchronization\" Call(\"Scroll::SyncVert\") Menu(\"SCROLL\") Icon(\"%a\\AkelFiles\\Plugs\\Scroll.dll\", 1)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\HexSel.dll\")\r\
    \"Hex code\" +Call(\"HexSel::Main\") Icon(\"%a\\AkelFiles\\Plugs\\HexSel.dll\", 0)\r\
UNSET(32)\r\
SEPARATOR1\r\
" L"\
SET(32, \"%a\\AkelFiles\\Plugs\\Hotkeys.dll\")\r\
    -\"Hotkeys...\" +Call(\"Hotkeys::Main\") Menu(\"HOTKEYS\") Icon(\"%a\\AkelFiles\\Plugs\\Hotkeys.dll\", 0)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\MinimizeToTray.dll\")\r\
    -\"Minimize to tray\" Call(\"MinimizeToTray::Now\") Menu(\"MINIMIZETOTRAY\") Icon(\"%a\\AkelFiles\\Plugs\\MinimizeToTray.dll\", 0)\r\
UNSET(32)\r\
SEPARATOR1\r\
" L"\
SET(32, \"%a\\AkelFiles\\Plugs\\Sounds.dll\")\r\
    \"Sound typing\" +Call(\"Sounds::Main\") Menu(\"SOUNDS\") Icon(\"%a\\AkelFiles\\Plugs\\Sounds.dll\", 0)\r\
UNSET(32)\r\
SET(32, \"%a\\AkelFiles\\Plugs\\Speech.dll\")\r\
    \"Machine reading\" +Call(\"Speech::Main\") Icon(\"%a\\AkelFiles\\Plugs\\Speech.dll\", 0)\r\
UNSET(32)\r\
SEPARATOR1\r";

  }
  return L"";
}

BOOL IsExtCallParamValid(LPARAM lParam, int nIndex)
{
  if (*((INT_PTR *)lParam) >= (INT_PTR)((nIndex + 1) * sizeof(INT_PTR)))
    return TRUE;
  return FALSE;
}

INT_PTR GetExtCallParam(LPARAM lParam, int nIndex)
{
  if (*((INT_PTR *)lParam) >= (INT_PTR)((nIndex + 1) * sizeof(INT_PTR)))
    return *(((INT_PTR *)lParam) + nIndex);
  return 0;
}

BOOL SetExtCallParam(LPARAM lParam, int nIndex, INT_PTR nData)
{
  if (*((INT_PTR *)lParam) >= (INT_PTR)((nIndex + 1) * sizeof(INT_PTR)))
  {
    *(((INT_PTR *)lParam) + nIndex)=nData;
    return TRUE;
  }
  return FALSE;
}

void InitCommon(PLUGINDATA *pd)
{
  bInitCommon=TRUE;
  hInstanceDLL=pd->hInstanceDLL;
  hInstanceEXE=pd->hInstanceEXE;
  hMainWnd=pd->hMainWnd;
  hMdiClient=pd->hMdiClient;
  hMainMenu=pd->hMainMenu;
  hMenuRecentFiles=pd->hMenuRecentFiles;
  hPopupEdit=GetSubMenu(pd->hPopupMenu, MENU_POPUP_EDIT);
  hMainIcon=pd->hMainIcon;
  hGlobalAccel=pd->hGlobalAccel;
  bOldWindows=pd->bOldWindows;
  nMDI=pd->nMDI;
  wLangModule=PRIMARYLANGID(pd->wLangModule);
  hHeap=GetProcessHeap();

  //Initialize WideFunc.h header
  WideInitialize();

  //Is Comctl32.dll 6.10 or higher
  if (LOWORD(pd->dwVerComctl32) > 6 || (LOWORD(pd->dwVerComctl32) == 6 && HIWORD(pd->dwVerComctl32) >= 10))
    bNewComctl32=TRUE;
  else
    bNewComctl32=FALSE;

  //Plugin name
  {
    int i;

    for (i=0; pd->wszFunction[i] != L':'; ++i)
      wszPluginName[i]=pd->wszFunction[i];
    wszPluginName[i]=L'\0';
  }
  xprintfW(wszPluginTitle, GetLangStringW(wLangModule, STRID_PLUGIN), wszPluginName);
  xstrcpynW(wszExeDir, pd->wszAkelDir, MAX_PATH);
  ReadOptions(0);
}

void InitMain()
{
  bInitMain=TRUE;

  //SubClass
  NewMainProcData=NULL;
  SendMessage(hMainWnd, AKD_SETMAINPROC, (WPARAM)NewMainProc, (LPARAM)&NewMainProcData);

  NewMainProcRetData=NULL;
  SendMessage(hMainWnd, AKD_SETMAINPROCRET, (WPARAM)NewMainProcRet, (LPARAM)&NewMainProcRetData);

  if (nMDI == WMD_MDI)
  {
    NewFrameProcRetData=NULL;
    SendMessage(hMainWnd, AKD_SETFRAMEPROCRET, (WPARAM)NewMainProcRet, (LPARAM)&NewFrameProcRetData);
  }
}

void UninitMain()
{
  bInitMain=FALSE;

  //Save options
  if (dwSaveFlags)
  {
    SaveOptions(dwSaveFlags);
    dwSaveFlags=0;
  }

  //Remove subclass
  if (NewMainProcData)
  {
    SendMessage(hMainWnd, AKD_SETMAINPROC, (WPARAM)NULL, (LPARAM)&NewMainProcData);
    NewMainProcData=NULL;
  }
  if (NewMainProcRetData)
  {
    SendMessage(hMainWnd, AKD_SETMAINPROCRET, (WPARAM)NULL, (LPARAM)&NewMainProcRetData);
    NewMainProcRetData=NULL;
  }
  if (NewFrameProcRetData)
  {
    SendMessage(hMainWnd, AKD_SETFRAMEPROCRET, (WPARAM)NULL, (LPARAM)&NewFrameProcRetData);
    NewFrameProcRetData=NULL;
  }

  //Destroy toolbar
  DestroyToolbarWindow(TRUE);
  FreeRows(&hRowListStack);
  FreeWideStr(&wszToolBarText);
}

//Entry point
BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved)
{
  if (fdwReason == DLL_PROCESS_ATTACH)
  {
  }
  else if (fdwReason == DLL_THREAD_ATTACH)
  {
  }
  else if (fdwReason == DLL_THREAD_DETACH)
  {
  }
  else if (fdwReason == DLL_PROCESS_DETACH)
  {
  }
  return TRUE;
}
