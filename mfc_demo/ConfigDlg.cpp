#include "framework.h"
#include "ConfigDlg.h"

IMPLEMENT_DYNAMIC(CConfigDlg, CDialog)

CConfigDlg::CConfigDlg(CWnd* pParent)
    : CDialog(IDD_CONFIG_DIALOG, pParent)
    , m_nPlayerCount(2)
    , m_gameMode(MODE_PLAYER)
    , m_bgColor(BG_LIGHTBLUE)
{
}

CConfigDlg::~CConfigDlg()
{
}

void CConfigDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CConfigDlg, CDialog)
    ON_CBN_SELCHANGE(IDC_PLAYERS_COMBO, &CConfigDlg::OnCbnSelchangePlayersCombo)
    ON_CBN_SELCHANGE(IDC_MODE_COMBO, &CConfigDlg::OnCbnSelchangeModeCombo)
    ON_CBN_SELCHANGE(IDC_COLOR_COMBO, &CConfigDlg::OnCbnSelchangeColorCombo)
END_MESSAGE_MAP()

BOOL CConfigDlg::OnInitDialog()
{
    CDialog::OnInitDialog();

    CComboBox* pPlayersCombo = (CComboBox*)GetDlgItem(IDC_PLAYERS_COMBO);
    CComboBox* pModeCombo = (CComboBox*)GetDlgItem(IDC_MODE_COMBO);
    CComboBox* pColorCombo = (CComboBox*)GetDlgItem(IDC_COLOR_COMBO);

    pPlayersCombo->AddString(_T("2人"));
    pPlayersCombo->AddString(_T("3人"));
    pPlayersCombo->AddString(_T("4人"));
    pPlayersCombo->AddString(_T("6人"));
    pPlayersCombo->SetCurSel(m_nPlayerCount / 2 - 1);

    pModeCombo->AddString(_T("玩家对战"));
    pModeCombo->AddString(_T("人机对战"));
    pModeCombo->SetCurSel(m_gameMode);

    pColorCombo->AddString(_T("白色"));
    pColorCombo->AddString(_T("浅蓝色"));
    pColorCombo->AddString(_T("浅绿色"));
    pColorCombo->AddString(_T("浅灰色"));
    pColorCombo->SetCurSel(m_bgColor);

    return TRUE;
}

void CConfigDlg::OnCbnSelchangePlayersCombo()
{
    CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_PLAYERS_COMBO);
    int sel = pCombo->GetCurSel();
    switch (sel)
    {
    case 0: m_nPlayerCount = 2; break;
    case 1: m_nPlayerCount = 3; break;
    case 2: m_nPlayerCount = 4; break;
    case 3: m_nPlayerCount = 6; break;
    default: m_nPlayerCount = 2; break;
    }
}

void CConfigDlg::OnCbnSelchangeModeCombo()
{
    CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_MODE_COMBO);
    int sel = pCombo->GetCurSel();
    m_gameMode = (sel == 0) ? MODE_PLAYER : MODE_AI;
}

void CConfigDlg::OnCbnSelchangeColorCombo()
{
    CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_COLOR_COMBO);
    int sel = pCombo->GetCurSel();
    m_bgColor = (BackgroundColor)sel;
}
