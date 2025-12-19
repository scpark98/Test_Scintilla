
// Test_ScintillaDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "Test_Scintilla.h"
#include "Test_ScintillaDlg.h"
#include "afxdialogex.h"

#include "Common/Functions.h"
#include "Common/CEdit/Scintilla/Scintilla_init.h"
#include <filesystem>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

KeywordStyle styles[] = {
	{"error", INDIC_ERROR, RGB(220, 50, 47)},
	{"fail", INDIC_FAIL, RGB(220, 50, 47)},
	{"warn",  INDIC_WARN,  RGB(255, 140, 0)},
};

// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CTestScintillaDlg 대화 상자



CTestScintillaDlg::CTestScintillaDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_TEST_SCINTILLA_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CTestScintillaDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CTestScintillaDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_SIZE()
	ON_WM_DROPFILES()
	ON_WM_WINDOWPOSCHANGED()
	ON_BN_CLICKED(IDOK, &CTestScintillaDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CTestScintillaDlg::OnBnClickedCancel)
END_MESSAGE_MAP()


// CTestScintillaDlg 메시지 처리기

BOOL CTestScintillaDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	DragAcceptFiles();

	init_lexilla_module(get_exe_directory(true));

	//m_rich = std::make_unique<CScintillaCtrl>();
	m_rich = (CScintillaCtrl*) new CScintillaCtrl();
	m_rich->Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER,
		CRect(0, 0, 100, 100), this, 1234);

	//CString sfile = _T("D:\\1.Projects_C++\\1.test\\Test_Scintilla\\Test_Scintilla.cpp");
	//CString sfile = _T("D:\\1.Projects_C++\\LogDiff\\bin\\test_log_data\\LiveWebClient16.log");
	CString sfile = _T("D:\\1.Projects_C++\\LogDiff\\bin\\test_log_data\\LiveWebAgent[20251216].log");
	m_rich->initial_loading_completed(false);
	m_rich->SetText(read(sfile));


	COLORREF cr_back = ivory;// RGB(255, 0, 0);
	m_rich->StyleSetFore(STYLE_DEFAULT, get_color_from_hexa_str(_T("DCDCCC")));
	m_rich->StyleSetBack(STYLE_DEFAULT, get_color_from_hexa_str(_T("3F3F3F")));
	m_rich->StyleSetSize(STYLE_DEFAULT, 10);
	m_rich->StyleSetFont(STYLE_DEFAULT, "Consolas");

	//StyleClearAll()을 호출해줘야 기본 글자색, 바탕색등이 제대로 표시된다.
	m_rich->StyleClearAll();

	//m_rich->SetILexer(m_pCLexer);

	m_rich->SendMessage(SCI_SETMARGINTYPEN, 0, SC_MARGIN_NUMBER);
	int count = m_rich->GetLineCount();
	CString sdigit = i2S(count);
	int charWidth = m_rich->TextWidth(STYLE_LINENUMBER, "9");
	m_rich->SetMarginWidthN(0, sdigit.GetLength() * charWidth + 8);

	m_rich->StyleSetFore(STYLE_LINENUMBER, get_color_from_hexa_str(_T("8A8A8A")));
	m_rich->StyleSetBack(STYLE_LINENUMBER, get_color_from_hexa_str(_T("0C0C0C")));

	m_rich->SetSelBack(TRUE, get_color_from_hexa_str(_T("585858")));
	m_rich->SetSelFore(TRUE, get_color_from_hexa_str(_T("000000")));

	m_rich->SetCaretFore(get_color_from_hexa_str(_T("DCDCCC")));
	//m_rich->SetCaretLineBack(get_color_from_hexa_str(_T("DCDCCC")));

	m_rich->SetExtraAscent(1);
	m_rich->SetExtraDescent(1);

	//m_rich->ClearCmdKey(SCK_ESCAPE);
	//m_rich->ClearCmdKey(VK_ESCAPE);
	//m_rich->ClearAllCmdKeys();

	init_keyword_style(m_rich);
	highlight_keyword(m_rich, 0);
	highlight_keyword(m_rich, 1);
	highlight_keyword(m_rich, 2);


	//for (int i = 0; i < count; i++)
	//{
	//	TRACE(_T("%d = %s"), i, m_rich->GetLine(i));
	//}

	CString str = m_rich->GetText(m_rich->GetTextLength());
	count = get_char_count(str, '\n');

	RestoreWindowPosition(&theApp, this);

	//m_rich->UsePopUp(Scintilla::PopUp::All);


	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}
void CTestScintillaDlg::init_keyword_style(CScintillaCtrl* rich)
{
	int style_count = sizeof(styles) / sizeof(styles[0]);

	for (int i = 0; i < style_count; i++)
	{
		rich->SendMessage(SCI_INDICSETSTYLE, i, INDIC_TEXTFORE);
		rich->SendMessage(SCI_INDICSETFORE, i, styles[i].cr);
	}
}

void CTestScintillaDlg::highlight_keyword(CScintillaCtrl* rich, int indicator)
{
	int length = (int)rich->SendMessage(SCI_GETTEXTLENGTH, 0, 0);

	rich->SendMessage(SCI_SETINDICATORCURRENT, indicator, 0);
	rich->SendMessage(SCI_INDICATORCLEARRANGE, 0, length);

	CString all_text = rich->GetText(length);
	CString keyword(styles[indicator].text);

	all_text.MakeLower();
	keyword.MakeLower();
	int pos = 0;

	while ((pos = all_text.Find(keyword, pos)) != -1)
	{
		rich->SendMessage(SCI_INDICATORFILLRANGE, pos, keyword.GetLength());
		pos += keyword.GetLength();
	}
}

void CTestScintillaDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CTestScintillaDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CTestScintillaDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CTestScintillaDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_rich && m_rich->m_hWnd)
	{
		m_rich->SetWindowPos(nullptr, 0, 0, cx, cy, SWP_NOZORDER);
	}
}

void CTestScintillaDlg::OnDropFiles(HDROP hDropInfo)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	TCHAR sfile[MAX_PATH];

	DragQueryFile(hDropInfo, 0, sfile, MAX_PATH);

	m_rich->SetText(read(sfile));
	CDialogEx::OnDropFiles(hDropInfo);
}

void CTestScintillaDlg::OnWindowPosChanged(WINDOWPOS* lpwndpos)
{
	CDialogEx::OnWindowPosChanged(lpwndpos);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	SaveWindowPosition(&theApp, this);
}

BOOL CTestScintillaDlg::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
#pragma warning(suppress: 26490)
	const NotifyHeader* pNMHdr{ reinterpret_cast<NotifyHeader*>(lParam) };
#pragma warning(suppress: 26496)
	AFXASSUME(pNMHdr != nullptr);

	auto pSCNotification{ reinterpret_cast<NotificationData*>(lParam) };
	SCNotification* scn = (SCNotification*)pNMHdr;
	CScintillaCtrl* rich = (CScintillaCtrl*)(CWnd::FromHandle((HWND)(scn->nmhdr.hwndFrom)));

	TRACE(_T("scn->nmhdr.code = %d, scn->ch = %d\n"), scn->nmhdr.code, scn->ch);
	//Notify()를 통해 esc키 종료 처리를 하려 했으나
	//모든 키를 무시하도록 설정하면 여기에서 esc를 처리할 수 있으나 에디터의 기본 편집 관련키도 모두 무시되고
	//esc키만 무시하려 해도 되지 않았다.
	//결국 CScintillaCtrl::PreTranslateMessage()에서 esc키를 그대로 통과시키고
	//CTestScintillaDlg::PreTranslateMessage()에서 처리하도록 함.
	if (scn->nmhdr.code == SCN_CHARADDED)
	{
		if (scn->ch == VK_ESCAPE)
		{
			OnBnClickedCancel();
			return TRUE;
		}
	}
	else if (scn->nmhdr.code == SCN_PAINTED && !rich->is_initial_loading_completed())
	{
		rich->initial_loading_completed(true);
		TRACE(_T("loading completed\n"));

		rich->ClearSelections();
		rich->ScrollToStart();
	}
	/*
	switch (pNMHdr->code)
	{
		case Notification::Key:
		{
			if (pSCNotification->ch == VK_ESCAPE)
				OnBnClickedCancel();
			break;
		}
		case Notification::StyleNeeded:
		{
	#pragma warning(suppress: 26486)
			//m_edit->OnStyleNeeded(pSCNotification);
			break;
		}
	}
	*/

	return __super::OnNotify(wParam, lParam, pResult);
}

void CTestScintillaDlg::OnBnClickedOk()
{

}

void CTestScintillaDlg::OnBnClickedCancel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_rich)
	{
		m_rich->DestroyWindow();
		delete m_rich;
	}

	CDialogEx::OnCancel();
}

BOOL CTestScintillaDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if (pMsg->message == WM_KEYDOWN)
	{
		switch (pMsg->wParam)
		{
			case VK_ESCAPE:
				OnBnClickedCancel();
				return TRUE;
		}
	}

	return CDialogEx::PreTranslateMessage(pMsg);
}
