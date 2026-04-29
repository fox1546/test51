#pragma once
#include "resource.h"
#include "CheckersGame.h"

class CConfigDlg : public CDialog
{
    DECLARE_DYNAMIC(CConfigDlg)

public:
    CConfigDlg(CWnd* pParent = nullptr);
    virtual ~CConfigDlg();

    enum { IDD = IDD_CONFIG_DIALOG };

    int m_nPlayerCount;
    GameMode m_gameMode;
    BackgroundColor m_bgColor;

protected:
    virtual void DoDataExchange(CDataExchange* pDX);

    DECLARE_MESSAGE_MAP()

public:
    virtual BOOL OnInitDialog();
    afx_msg void OnCbnSelchangePlayersCombo();
    afx_msg void OnCbnSelchangeModeCombo();
    afx_msg void OnCbnSelchangeColorCombo();
};
