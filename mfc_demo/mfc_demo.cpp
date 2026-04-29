#include "framework.h"
#include "mfc_demo.h"

#define MAX_LOADSTRING 100

HINSTANCE hInst;
WCHAR szTitle[MAX_LOADSTRING];
WCHAR szWindowClass[MAX_LOADSTRING];

static CheckersGame g_game;
static int g_nPlayerCount = 2;
static GameMode g_gameMode = MODE_PLAYER;
static BackgroundColor g_bgColor = BG_LIGHTBLUE;
static bool g_bConfigDialogShown = false;

static std::vector<Position> g_animationPath;
static int g_animationStep = 0;
static bool g_bAnimating = false;

ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

static void DrawBoard(HDC hdc, HWND hWnd);
static void DrawHexagon(HDC hdc, int x, int y, int size);
static POINT BoardToScreen(const Position& pos);
static Position ScreenToBoard(POINT pt);
static void OnConfig(HWND hWnd);
static void OnStart(HWND hWnd);
static void OnLButtonDown(HWND hWnd, POINT pt);
static void OnAIMove(HWND hWnd);
static void OnAnimateStep(HWND hWnd);
static void ShowGameOver(HWND hWnd, PlayerColor winner);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_MFCDEMO, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_MFCDEMO));

    MSG msg;

    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}

ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_MFCDEMO));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_MFCDEMO);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance;

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, 800, 700, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            switch (wmId)
            {
            case IDM_CONFIG:
                OnConfig(hWnd);
                break;
            case IDM_START:
                OnStart(hWnd);
                break;
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            
            RECT rcClient;
            GetClientRect(hWnd, &rcClient);
            
            HDC hdcMem = CreateCompatibleDC(hdc);
            HBITMAP hbmMem = CreateCompatibleBitmap(hdc, rcClient.right, rcClient.bottom);
            HBITMAP hbmOld = (HBITMAP)SelectObject(hdcMem, hbmMem);
            
            FillRect(hdcMem, &rcClient, (HBRUSH)GetStockObject(WHITE_BRUSH));
            
            DrawBoard(hdcMem, hWnd);
            
            BitBlt(hdc, 0, 0, rcClient.right, rcClient.bottom, hdcMem, 0, 0, SRCCOPY);
            
            SelectObject(hdcMem, hbmOld);
            DeleteObject(hbmMem);
            DeleteDC(hdcMem);
            
            EndPaint(hWnd, &ps);
        }
        break;
    case WM_LBUTTONDOWN:
        {
            POINT pt;
            pt.x = LOWORD(lParam);
            pt.y = HIWORD(lParam);
            OnLButtonDown(hWnd, pt);
        }
        break;
    case WM_TIMER:
        {
            UINT_PTR timerId = wParam;
            if (timerId == 1)
            {
                KillTimer(hWnd, 1);
                OnAIMove(hWnd);
            }
            else if (timerId == 2)
            {
                OnAnimateStep(hWnd);
            }
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}

POINT BoardToScreen(const Position& pos)
{
    POINT pt;
    int offsetX = 200;
    int offsetY = 50;
    int size = CELL_SIZE;
    
    pt.x = offsetX + pos.x * size * 3 / 4;
    pt.y = offsetY + (pos.y * 2 + (pos.x % 2)) * size / 2;
    
    return pt;
}

Position ScreenToBoard(POINT pt)
{
    Position pos;
    int offsetX = 200;
    int offsetY = 50;
    int size = CELL_SIZE;
    
    pos.x = MulDiv(pt.x - offsetX, 4, 3 * size);
    
    int xAdjust = (pos.x % 2) ? 0 : size / 2;
    pos.y = MulDiv(pt.y - offsetY - xAdjust, 2, size);
    
    int minDist = INT_MAX;
    Position bestPos = pos;
    
    for (int dx = -1; dx <= 1; dx++)
    {
        for (int dy = -1; dy <= 1; dy++)
        {
            Position testPos(pos.x + dx, pos.y + dy);
            if (!g_game.IsValidPosition(testPos))
                continue;
            
            POINT testPt = BoardToScreen(testPos);
            int dist = (pt.x - testPt.x) * (pt.x - testPt.x) + (pt.y - testPt.y) * (pt.y - testPt.y);
            
            if (dist < minDist)
            {
                minDist = dist;
                bestPos = testPos;
            }
        }
    }
    
    if (minDist > size * size)
    {
        return Position(-1, -1);
    }
    
    return bestPos;
}

void DrawHexagon(HDC hdc, int x, int y, int size)
{
    POINT pts[6];
    double angle = 0.0;
    
    for (int i = 0; i < 6; i++)
    {
        pts[i].x = x + (LONG)(size * cos(angle));
        pts[i].y = y + (LONG)(size * sin(angle));
        angle += 3.14159 / 3.0;
    }
    
    Polygon(hdc, pts, 6);
}

void DrawBoard(HDC hdc, HWND hWnd)
{
    COLORREF bgColor = g_game.GetBackgroundColorRef();
    if (!g_game.IsGameStarted())
    {
        bgColor = RGB(220, 240, 255);
    }
    
    HBRUSH hBgBrush = CreateSolidBrush(bgColor);
    RECT rc;
    GetClientRect(hWnd, &rc);
    FillRect(hdc, &rc, hBgBrush);
    DeleteObject(hBgBrush);
    
    if (!g_game.IsGameStarted())
    {
        SetTextAlign(hdc, TA_CENTER | TA_TOP);
        SetBkMode(hdc, TRANSPARENT);
        HFONT hFont = CreateFont(36, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, _T("Arial"));
        HFONT hOldFont = (HFONT)SelectObject(hdc, hFont);
        
        TextOut(hdc, rc.right / 2, 100, _T("Checkers Game"), _tcslen(_T("Checkers Game")));
        
        SelectObject(hdc, hOldFont);
        DeleteObject(hFont);
        
        hFont = CreateFont(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, _T("Arial"));
        hOldFont = (HFONT)SelectObject(hdc, hFont);
        
        TextOut(hdc, rc.right / 2, 180, _T("Click Menu->Config to setup game"), _tcslen(_T("Click Menu->Config to setup game")));
        TextOut(hdc, rc.right / 2, 220, _T("Then click Menu->Start to begin"), _tcslen(_T("Then click Menu->Start to begin")));
        
        SelectObject(hdc, hOldFont);
        DeleteObject(hFont);
        return;
    }
    
    int size = CELL_SIZE / 2;
    HBRUSH hBoardBrush = CreateSolidBrush(RGB(240, 220, 180));
    HPEN hBoardPen = CreatePen(PS_SOLID, 1, RGB(128, 128, 128));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hBoardPen);
    
    for (int y = 0; y < BOARD_SIZE; y++)
    {
        for (int x = 0; x < BOARD_SIZE; x++)
        {
            Position pos(x, y);
            if (!g_game.IsValidPosition(pos))
                continue;
            
            POINT pt = BoardToScreen(pos);
            
            HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBoardBrush);
            DrawHexagon(hdc, pt.x, pt.y, size);
            SelectObject(hdc, hOldBrush);
        }
    }
    
    if (g_game.IsPieceSelected())
    {
        std::vector<Position> validMoves = g_game.GetValidMoves(g_game.GetSelectedPosition());
        
        HBRUSH hHighlightBrush = CreateSolidBrush(RGB(255, 255, 128));
        for (const Position& pos : validMoves)
        {
            POINT pt = BoardToScreen(pos);
            HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hHighlightBrush);
            DrawHexagon(hdc, pt.x, pt.y, size);
            SelectObject(hdc, hOldBrush);
        }
        DeleteObject(hHighlightBrush);
    }
    
    if (g_game.IsAnimatingMove() && !g_animationPath.empty())
    {
        HPEN hTrailPen = CreatePen(PS_SOLID, 3, RGB(255, 0, 0));
        HPEN hOldTrailPen = (HPEN)SelectObject(hdc, hTrailPen);
        
        for (size_t i = 1; i < g_animationPath.size(); i++)
        {
            POINT pt1 = BoardToScreen(g_animationPath[i - 1]);
            POINT pt2 = BoardToScreen(g_animationPath[i]);
            
            MoveToEx(hdc, pt1.x, pt1.y, nullptr);
            LineTo(hdc, pt2.x, pt2.y);
        }
        
        SelectObject(hdc, hOldTrailPen);
        DeleteObject(hTrailPen);
    }
    
    for (int y = 0; y < BOARD_SIZE; y++)
    {
        for (int x = 0; x < BOARD_SIZE; x++)
        {
            Position pos(x, y);
            PlayerColor piece = g_game.GetPieceAt(pos);
            
            if (piece != PLAYER_NONE)
            {
                POINT pt = BoardToScreen(pos);
                COLORREF color = g_game.GetPlayerColorRef(piece);
                
                HBRUSH hPieceBrush = CreateSolidBrush(color);
                HPEN hPiecePen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
                
                HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hPieceBrush);
                HPEN hOldPen2 = (HPEN)SelectObject(hdc, hPiecePen);
                
                Ellipse(hdc, pt.x - PIECE_RADIUS, pt.y - PIECE_RADIUS,
                    pt.x + PIECE_RADIUS, pt.y + PIECE_RADIUS);
                
                SelectObject(hdc, hOldPen2);
                SelectObject(hdc, hOldBrush);
                DeleteObject(hPieceBrush);
                DeleteObject(hPiecePen);
            }
        }
    }
    
    if (g_game.IsPieceSelected())
    {
        Position selPos = g_game.GetSelectedPosition();
        POINT pt = BoardToScreen(selPos);
        
        HPEN hSelectPen = CreatePen(PS_SOLID, 3, RGB(255, 0, 0));
        HPEN hOldSelectPen = (HPEN)SelectObject(hdc, hSelectPen);
        HBRUSH hOldBrush2 = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
        
        Ellipse(hdc, pt.x - PIECE_RADIUS - 4, pt.y - PIECE_RADIUS - 4,
            pt.x + PIECE_RADIUS + 4, pt.y + PIECE_RADIUS + 4);
        
        SelectObject(hdc, hOldBrush2);
        SelectObject(hdc, hOldSelectPen);
        DeleteObject(hSelectPen);
    }
    
    SelectObject(hdc, hOldPen);
    DeleteObject(hBoardBrush);
    DeleteObject(hBoardPen);
    
    SetTextAlign(hdc, TA_LEFT | TA_TOP);
    SetBkMode(hdc, TRANSPARENT);
    HFONT hStatusFont = CreateFont(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, _T("Arial"));
    HFONT hOldFont = (HFONT)SelectObject(hdc, hStatusFont);
    
    CString statusText;
    if (g_game.IsGameOver())
    {
        statusText.Format(_T("Game Over! %s Wins!"), g_game.GetPlayerName(g_game.GetWinner()));
    }
    else
    {
        statusText.Format(_T("Current Turn: %s"), g_game.GetPlayerName(g_game.GetCurrentPlayer()));
        if (g_gameMode == MODE_AI && g_game.GetCurrentPlayer() != PLAYER_RED)
        {
            statusText += _T(" (AI thinking...)");
        }
    }
    
    SetTextColor(hdc, RGB(0, 0, 128));
    TextOut(hdc, 10, 10, statusText, statusText.GetLength());
    
    const GameStats& stats = g_game.GetStats();
    CString statsText;
    statsText.Format(_T("Total Moves: %d   Player Moves: %d   AI Moves: %d"), 
        stats.totalMoves, stats.playerMoves, stats.aiMoves);
    SetTextColor(hdc, RGB(128, 128, 128));
    TextOut(hdc, 10, 35, statsText, statsText.GetLength());
    
    SelectObject(hdc, hOldFont);
    DeleteObject(hStatusFont);
}

void OnConfig(HWND hWnd)
{
    g_bConfigDialogShown = true;
    
    CConfigDlg dlg;
    dlg.m_nPlayerCount = g_nPlayerCount;
    dlg.m_gameMode = g_gameMode;
    dlg.m_bgColor = g_bgColor;
    
    if (dlg.DoModal() == IDOK)
    {
        g_nPlayerCount = dlg.m_nPlayerCount;
        g_gameMode = dlg.m_gameMode;
        g_bgColor = dlg.m_bgColor;
        
        if (g_game.IsGameStarted())
        {
            g_game.Initialize(g_nPlayerCount, g_gameMode, g_bgColor);
        }
        else
        {
            g_game.Initialize(g_nPlayerCount, g_gameMode, g_bgColor);
            g_game.ResetGame();
        }
        
        InvalidateRect(hWnd, nullptr, TRUE);
    }
}

void OnStart(HWND hWnd)
{
    g_game.Initialize(g_nPlayerCount, g_gameMode, g_bgColor);
    g_game.ResetGame();
    g_bAnimating = false;
    g_animationPath.clear();
    
    InvalidateRect(hWnd, nullptr, TRUE);
    
    if (g_gameMode == MODE_AI && g_game.GetCurrentPlayer() != PLAYER_RED)
    {
        SetTimer(hWnd, 1, 500, nullptr);
    }
}

void OnLButtonDown(HWND hWnd, POINT pt)
{
    if (!g_game.IsGameStarted() || g_game.IsGameOver() || g_bAnimating)
        return;
    
    if (g_gameMode == MODE_AI && g_game.GetCurrentPlayer() != PLAYER_RED)
        return;
    
    Position boardPos = ScreenToBoard(pt);
    
    if (boardPos.x < 0 || boardPos.y < 0)
        return;
    
    if (g_game.IsPieceSelected())
    {
        if (g_game.CanMoveTo(g_game.GetSelectedPosition(), boardPos))
        {
            Position fromPos = g_game.GetSelectedPosition();
            
            g_animationPath.clear();
            g_animationPath.push_back(fromPos);
            
            std::vector<Position> validMoves = g_game.GetValidMoves(fromPos);
            bool isJump = false;
            for (size_t i = 0; i < validMoves.size(); i++)
            {
                if (validMoves[i] == boardPos)
                {
                    int dx = abs(validMoves[i].x - fromPos.x);
                    int dy = abs(validMoves[i].y - fromPos.y);
                    if (dx > 1 || dy > 1)
                    {
                        isJump = true;
                    }
                    break;
                }
            }
            
            if (isJump)
            {
                std::vector<Move> jumps = g_game.GetAllJumps(fromPos);
                for (const Move& jump : jumps)
                {
                    if (jump.to == boardPos)
                    {
                        for (const Position& pathPos : jump.path)
                        {
                            g_animationPath.push_back(pathPos);
                        }
                        break;
                    }
                }
            }
            else
            {
                g_animationPath.push_back(boardPos);
            }
            
            g_bAnimating = true;
            g_animationStep = 0;
            g_game.SetAnimatingMove(true);
            g_game.SetMovePath(g_animationPath);
            
            SetTimer(hWnd, 2, 200, nullptr);
            
            g_game.MovePiece(fromPos, boardPos);
            g_game.DeselectPiece();
            
            g_game.CheckGameOver();
            
            if (g_game.IsGameOver())
            {
                ShowGameOver(hWnd, g_game.GetWinner());
            }
            
            InvalidateRect(hWnd, nullptr, TRUE);
        }
        else if (g_game.CanSelectPiece(boardPos))
        {
            g_game.SelectPiece(boardPos);
            InvalidateRect(hWnd, nullptr, TRUE);
        }
        else
        {
            g_game.DeselectPiece();
            InvalidateRect(hWnd, nullptr, TRUE);
        }
    }
    else
    {
        if (g_game.CanSelectPiece(boardPos))
        {
            g_game.SelectPiece(boardPos);
            InvalidateRect(hWnd, nullptr, TRUE);
        }
    }
}

void OnAIMove(HWND hWnd)
{
    if (!g_game.IsGameStarted() || g_game.IsGameOver())
        return;
    
    if (g_gameMode == MODE_AI && g_game.GetCurrentPlayer() != PLAYER_RED)
    {
        g_game.ExecuteAI();
        g_bAnimating = false;
        
        InvalidateRect(hWnd, nullptr, TRUE);
        
        if (g_game.IsGameOver())
        {
            KillTimer(hWnd, 1);
            ShowGameOver(hWnd, g_game.GetWinner());
            return;
        }
        
        if (g_gameMode == MODE_AI && g_game.GetCurrentPlayer() != PLAYER_RED)
        {
            SetTimer(hWnd, 1, 800, nullptr);
        }
    }
}

void OnAnimateStep(HWND hWnd)
{
    g_animationStep++;
    
    if (g_animationStep >= (int)g_animationPath.size())
    {
        KillTimer(hWnd, 2);
        g_bAnimating = false;
        g_game.SetAnimatingMove(false);
        g_animationPath.clear();
        
        if (g_gameMode == MODE_AI && g_game.GetCurrentPlayer() != PLAYER_RED)
        {
            SetTimer(hWnd, 1, 500, nullptr);
        }
        
        InvalidateRect(hWnd, nullptr, TRUE);
    }
    else
    {
        InvalidateRect(hWnd, nullptr, TRUE);
    }
}

void ShowGameOver(HWND hWnd, PlayerColor winner)
{
    KillTimer(hWnd, 1);
    KillTimer(hWnd, 2);
    
    const GameStats& stats = g_game.GetStats();
    CString msg;
    msg.Format(_T("Game Over!\n\n")
        _T("Winner: %s\n\n")
        _T("Statistics:\n")
        _T("  Total Moves: %d\n")
        _T("  Player Moves: %d\n")
        _T("  AI Moves: %d\n"),
        g_game.GetPlayerName(winner),
        stats.totalMoves,
        stats.playerMoves,
        stats.aiMoves);
    
    MessageBox(hWnd, msg, _T("Game Over"), MB_OK | MB_ICONINFORMATION);
}
