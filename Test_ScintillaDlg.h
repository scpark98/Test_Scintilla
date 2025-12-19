
// Test_ScintillaDlg.h: 헤더 파일
//

#pragma once

#include "Common/CEdit/Scintilla/ScintillaCtrl.h"
#include <memory>

enum {
	INDIC_ERROR = 0,
	INDIC_FAIL,
	INDIC_WARN = 1,
};

struct KeywordStyle {
	const char* text;
	int indicator;
	COLORREF cr;
};

using namespace Scintilla;

// CTestScintillaDlg 대화 상자
class CTestScintillaDlg : public CDialogEx
{
// 생성입니다.
public:
	CTestScintillaDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

	//std::unique_ptr<CScintillaCtrl> m_rich = NULL;
	CScintillaCtrl*		m_rich = NULL;

	void				init_keyword_style(CScintillaCtrl* rich);
	void				highlight_keyword(CScintillaCtrl* rich, int indicator);


// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_TEST_SCINTILLA_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDropFiles(HDROP hDropInfo);
	afx_msg void OnWindowPosChanged(WINDOWPOS* lpwndpos);
	BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult) override;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};
