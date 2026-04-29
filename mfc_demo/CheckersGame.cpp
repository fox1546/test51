#include "framework.h"
#include "CheckersGame.h"

CheckersGame::CheckersGame()
    : m_bGameStarted(false)
    , m_bGameOver(false)
    , m_playerCount(2)
    , m_gameMode(MODE_PLAYER)
    , m_bgColor(BG_LIGHTBLUE)
    , m_currentPlayer(PLAYER_RED)
    , m_winner(PLAYER_NONE)
    , m_bPieceSelected(false)
    , m_bAnimatingMove(false)
{
    memset(m_board, 0, sizeof(m_board));
}

CheckersGame::~CheckersGame()
{
}

void CheckersGame::Initialize(int playerCount, GameMode mode, BackgroundColor bgColor)
{
    m_playerCount = playerCount;
    m_gameMode = mode;
    m_bgColor = bgColor;
    
    m_activePlayers.clear();
    
    switch (playerCount)
    {
    case 2:
        m_activePlayers.push_back(PLAYER_RED);
        m_activePlayers.push_back(PLAYER_BLUE);
        break;
    case 3:
        m_activePlayers.push_back(PLAYER_RED);
        m_activePlayers.push_back(PLAYER_GREEN);
        m_activePlayers.push_back(PLAYER_BLUE);
        break;
    case 4:
        m_activePlayers.push_back(PLAYER_GREEN);
        m_activePlayers.push_back(PLAYER_BLUE);
        m_activePlayers.push_back(PLAYER_YELLOW);
        m_activePlayers.push_back(PLAYER_ORANGE);
        break;
    case 6:
        m_activePlayers.push_back(PLAYER_RED);
        m_activePlayers.push_back(PLAYER_GREEN);
        m_activePlayers.push_back(PLAYER_BLUE);
        m_activePlayers.push_back(PLAYER_YELLOW);
        m_activePlayers.push_back(PLAYER_PURPLE);
        m_activePlayers.push_back(PLAYER_ORANGE);
        break;
    default:
        m_activePlayers.push_back(PLAYER_RED);
        m_activePlayers.push_back(PLAYER_BLUE);
        break;
    }
    
    ResetGame();
}

void CheckersGame::ResetGame()
{
    m_bGameStarted = true;
    m_bGameOver = false;
    m_currentPlayer = m_activePlayers.empty() ? PLAYER_RED : m_activePlayers[0];
    m_winner = PLAYER_NONE;
    m_bPieceSelected = false;
    m_bAnimatingMove = false;
    m_stats = GameStats();
    m_movePath.clear();
    
    InitializeBoard();
}

void CheckersGame::InitializeBoard()
{
    memset(m_board, 0, sizeof(m_board));
    
    for (PlayerColor player : m_activePlayers)
    {
        std::vector<Position> startPos = GetPlayerStartPositions(player);
        PlacePlayerPieces(player, startPos);
    }
}

void CheckersGame::PlacePlayerPieces(PlayerColor player, const std::vector<Position>& positions)
{
    for (const Position& pos : positions)
    {
        if (IsValidPosition(pos))
        {
            m_board[pos.y][pos.x] = player;
        }
    }
}

std::vector<Position> CheckersGame::GetPlayerStartPositions(PlayerColor player) const
{
    std::vector<Position> positions;
    
    switch (player)
    {
    case PLAYER_RED:
        for (int i = 0; i < 4; i++)
        {
            positions.push_back(Position(8, i));
        }
        for (int i = 0; i < 3; i++)
        {
            positions.push_back(Position(7, i));
            positions.push_back(Position(9, i));
        }
        for (int i = 0; i < 2; i++)
        {
            positions.push_back(Position(6, i));
            positions.push_back(Position(10, i));
        }
        positions.push_back(Position(5, 0));
        positions.push_back(Position(11, 0));
        break;
        
    case PLAYER_GREEN:
        for (int i = 12; i < 16; i++)
        {
            positions.push_back(Position(i, i - 8));
        }
        for (int i = 12; i < 15; i++)
        {
            positions.push_back(Position(i, i - 7));
            positions.push_back(Position(i + 1, i - 8));
        }
        for (int i = 12; i < 14; i++)
        {
            positions.push_back(Position(i, i - 6));
            positions.push_back(Position(i + 2, i - 8));
        }
        positions.push_back(Position(12, 6));
        positions.push_back(Position(15, 3));
        break;
        
    case PLAYER_BLUE:
        for (int i = 12; i < 16; i++)
        {
            positions.push_back(Position(i, 16));
        }
        for (int i = 13; i < 16; i++)
        {
            positions.push_back(Position(i - 1, 16));
            positions.push_back(Position(i, 15));
        }
        for (int i = 14; i < 16; i++)
        {
            positions.push_back(Position(i - 2, 16));
            positions.push_back(Position(i, 14));
        }
        positions.push_back(Position(11, 16));
        positions.push_back(Position(15, 13));
        break;
        
    case PLAYER_YELLOW:
        for (int i = 0; i < 4; i++)
        {
            positions.push_back(Position(i, i + 8));
        }
        for (int i = 0; i < 3; i++)
        {
            positions.push_back(Position(i, i + 9));
            positions.push_back(Position(i + 1, i + 8));
        }
        for (int i = 0; i < 2; i++)
        {
            positions.push_back(Position(i, i + 10));
            positions.push_back(Position(i + 2, i + 8));
        }
        positions.push_back(Position(0, 11));
        positions.push_back(Position(3, 10));
        break;
        
    case PLAYER_PURPLE:
        for (int i = 0; i < 4; i++)
        {
            positions.push_back(Position(i, 0));
        }
        for (int i = 0; i < 3; i++)
        {
            positions.push_back(Position(i, 1));
            positions.push_back(Position(i + 1, 0));
        }
        for (int i = 0; i < 2; i++)
        {
            positions.push_back(Position(i, 2));
            positions.push_back(Position(i + 2, 0));
        }
        positions.push_back(Position(0, 3));
        positions.push_back(Position(3, 0));
        break;
        
    case PLAYER_ORANGE:
        for (int i = 13; i < 17; i++)
        {
            positions.push_back(Position(i, 24 - i));
        }
        for (int i = 12; i < 15; i++)
        {
            positions.push_back(Position(i, 24 - i));
            positions.push_back(Position(i + 1, 23 - i));
        }
        for (int i = 11; i < 13; i++)
        {
            positions.push_back(Position(i, 24 - i));
            positions.push_back(Position(i + 2, 22 - i));
        }
        positions.push_back(Position(10, 14));
        positions.push_back(Position(12, 11));
        break;
    }
    
    return positions;
}

std::vector<Position> CheckersGame::GetPlayerTargetPositions(PlayerColor player) const
{
    std::vector<Position> positions;
    
    switch (player)
    {
    case PLAYER_RED:
        for (int i = 12; i < 16; i++)
        {
            positions.push_back(Position(i, 16));
        }
        for (int i = 13; i < 16; i++)
        {
            positions.push_back(Position(i - 1, 16));
            positions.push_back(Position(i, 15));
        }
        for (int i = 14; i < 16; i++)
        {
            positions.push_back(Position(i - 2, 16));
            positions.push_back(Position(i, 14));
        }
        positions.push_back(Position(11, 16));
        positions.push_back(Position(15, 13));
        break;
        
    case PLAYER_GREEN:
        for (int i = 0; i < 4; i++)
        {
            positions.push_back(Position(i, i + 8));
        }
        for (int i = 0; i < 3; i++)
        {
            positions.push_back(Position(i, i + 9));
            positions.push_back(Position(i + 1, i + 8));
        }
        for (int i = 0; i < 2; i++)
        {
            positions.push_back(Position(i, i + 10));
            positions.push_back(Position(i + 2, i + 8));
        }
        positions.push_back(Position(0, 11));
        positions.push_back(Position(3, 10));
        break;
        
    case PLAYER_BLUE:
        for (int i = 0; i < 4; i++)
        {
            positions.push_back(Position(8, i));
        }
        for (int i = 0; i < 3; i++)
        {
            positions.push_back(Position(7, i));
            positions.push_back(Position(9, i));
        }
        for (int i = 0; i < 2; i++)
        {
            positions.push_back(Position(6, i));
            positions.push_back(Position(10, i));
        }
        positions.push_back(Position(5, 0));
        positions.push_back(Position(11, 0));
        break;
        
    case PLAYER_YELLOW:
        for (int i = 12; i < 16; i++)
        {
            positions.push_back(Position(i, i - 8));
        }
        for (int i = 12; i < 15; i++)
        {
            positions.push_back(Position(i, i - 7));
            positions.push_back(Position(i + 1, i - 8));
        }
        for (int i = 12; i < 14; i++)
        {
            positions.push_back(Position(i, i - 6));
            positions.push_back(Position(i + 2, i - 8));
        }
        positions.push_back(Position(12, 6));
        positions.push_back(Position(15, 3));
        break;
        
    case PLAYER_PURPLE:
        for (int i = 13; i < 17; i++)
        {
            positions.push_back(Position(i, 24 - i));
        }
        for (int i = 12; i < 15; i++)
        {
            positions.push_back(Position(i, 24 - i));
            positions.push_back(Position(i + 1, 23 - i));
        }
        for (int i = 11; i < 13; i++)
        {
            positions.push_back(Position(i, 24 - i));
            positions.push_back(Position(i + 2, 22 - i));
        }
        positions.push_back(Position(10, 14));
        positions.push_back(Position(12, 11));
        break;
        
    case PLAYER_ORANGE:
        for (int i = 0; i < 4; i++)
        {
            positions.push_back(Position(i, 0));
        }
        for (int i = 0; i < 3; i++)
        {
            positions.push_back(Position(i, 1));
            positions.push_back(Position(i + 1, 0));
        }
        for (int i = 0; i < 2; i++)
        {
            positions.push_back(Position(i, 2));
            positions.push_back(Position(i + 2, 0));
        }
        positions.push_back(Position(0, 3));
        positions.push_back(Position(3, 0));
        break;
    }
    
    return positions;
}

bool CheckersGame::IsValidPosition(const Position& pos) const
{
    if (pos.x < 0 || pos.x >= BOARD_SIZE || pos.y < 0 || pos.y >= BOARD_SIZE)
        return false;
    
    int x = pos.x;
    int y = pos.y;
    int center = BOARD_SIZE / 2;
    
    int distance = abs(x - center) + abs(y - center) + abs((x + y) - (center + center));
    distance /= 2;
    
    return distance <= 8;
}

bool CheckersGame::IsOccupied(const Position& pos) const
{
    if (!IsValidPosition(pos))
        return false;
    return m_board[pos.y][pos.x] != PLAYER_NONE;
}

PlayerColor CheckersGame::GetPieceAt(const Position& pos) const
{
    if (!IsValidPosition(pos))
        return PLAYER_NONE;
    return m_board[pos.y][pos.x];
}

void CheckersGame::SetPieceAt(const Position& pos, PlayerColor color)
{
    if (IsValidPosition(pos))
    {
        m_board[pos.y][pos.x] = color;
    }
}

bool CheckersGame::CanSelectPiece(const Position& pos) const
{
    if (!IsValidPosition(pos))
        return false;
    return GetPieceAt(pos) == m_currentPlayer;
}

bool CheckersGame::SelectPiece(const Position& pos)
{
    if (!CanSelectPiece(pos))
        return false;
    
    m_selectedPos = pos;
    m_bPieceSelected = true;
    return true;
}

void CheckersGame::DeselectPiece()
{
    m_bPieceSelected = false;
}

std::vector<Position> CheckersGame::GetValidMoves(const Position& pos) const
{
    std::vector<Position> moves;
    
    if (!IsValidPosition(pos))
        return moves;
    
    Position directions[] = {
        Position(-1, 0), Position(1, 0),
        Position(0, -1), Position(0, 1),
        Position(-1, 1), Position(1, -1)
    };
    
    for (int i = 0; i < 6; i++)
    {
        Position adjacent(pos.x + directions[i].x, pos.y + directions[i].y);
        if (IsValidPosition(adjacent) && !IsOccupied(adjacent))
        {
            moves.push_back(adjacent);
        }
    }
    
    std::vector<Move> allJumps = GetAllJumps(pos);
    for (const Move& jump : allJumps)
    {
        moves.push_back(jump.to);
    }
    
    return moves;
}

bool CheckersGame::CanMoveTo(const Position& from, const Position& to) const
{
    std::vector<Position> moves = GetValidMoves(from);
    for (const Position& pos : moves)
    {
        if (pos == to)
            return true;
    }
    return false;
}

bool CheckersGame::MovePiece(const Position& from, const Position& to)
{
    if (!CanMoveTo(from, to))
        return false;
    
    PlayerColor piece = GetPieceAt(from);
    SetPieceAt(from, PLAYER_NONE);
    SetPieceAt(to, piece);
    
    m_stats.totalMoves++;
    if (m_gameMode == MODE_AI && m_currentPlayer != PLAYER_RED)
    {
        m_stats.aiMoves++;
    }
    else
    {
        m_stats.playerMoves++;
    }
    
    return true;
}

bool CheckersGame::IsAdjacent(const Position& pos1, const Position& pos2) const
{
    int dx = abs(pos1.x - pos2.x);
    int dy = abs(pos1.y - pos2.y);
    
    if ((dx == 1 && dy == 0) || (dx == 0 && dy == 1))
        return true;
    if (dx == 1 && dy == 1 && (pos1.x + pos1.y == pos2.x + pos2.y))
        return true;
    
    return false;
}

bool CheckersGame::CanJumpOver(const Position& from, const Position& to, Position& landing) const
{
    if (!IsValidPosition(from) || !IsValidPosition(to))
        return false;
    
    if (!IsOccupied(to))
        return false;
    
    int dx = to.x - from.x;
    int dy = to.y - from.y;
    
    landing.x = to.x + dx;
    landing.y = to.y + dy;
    
    return IsValidPosition(landing) && !IsOccupied(landing);
}

void CheckersGame::FindAllJumps(const Position& pos, std::list<Position>& path, std::vector<Move>& moves) const
{
    Position directions[] = {
        Position(-1, 0), Position(1, 0),
        Position(0, -1), Position(0, 1),
        Position(-1, 1), Position(1, -1)
    };
    
    for (int i = 0; i < 6; i++)
    {
        Position middle(pos.x + directions[i].x, pos.y + directions[i].y);
        Position landing;
        
        if (CanJumpOver(pos, middle, landing))
        {
            bool alreadyVisited = false;
            for (const Position& visited : path)
            {
                if (visited == landing)
                {
                    alreadyVisited = true;
                    break;
                }
            }
            
            if (!alreadyVisited)
            {
                path.push_back(landing);
                
                Move move;
                move.from = path.front();
                move.to = landing;
                move.path = path;
                move.isJump = true;
                moves.push_back(move);
                
                FindAllJumps(landing, path, moves);
                path.pop_back();
            }
        }
    }
}

std::vector<Move> CheckersGame::GetAllJumps(const Position& pos) const
{
    std::vector<Move> moves;
    std::list<Position> path;
    path.push_back(pos);
    FindAllJumps(pos, path, moves);
    return moves;
}

void CheckersGame::NextPlayer()
{
    if (m_activePlayers.empty())
        return;
    
    size_t currentIndex = 0;
    for (size_t i = 0; i < m_activePlayers.size(); i++)
    {
        if (m_activePlayers[i] == m_currentPlayer)
        {
            currentIndex = i;
            break;
        }
    }
    
    size_t nextIndex = (currentIndex + 1) % m_activePlayers.size();
    m_currentPlayer = m_activePlayers[nextIndex];
    m_stats.currentPlayerMoves = 0;
}

bool CheckersGame::CheckWinCondition(PlayerColor player) const
{
    std::vector<Position> targetPos = GetPlayerTargetPositions(player);
    
    for (const Position& pos : targetPos)
    {
        if (GetPieceAt(pos) != player)
            return false;
    }
    
    return true;
}

void CheckersGame::CheckGameOver()
{
    for (PlayerColor player : m_activePlayers)
    {
        if (CheckWinCondition(player))
        {
            m_winner = player;
            m_bGameOver = true;
            break;
        }
    }
}

void CheckersGame::ExecuteAI()
{
    if (!m_bGameStarted || m_bGameOver)
        return;
    
    if (m_gameMode == MODE_AI && m_currentPlayer != PLAYER_RED)
    {
        Move bestMove = FindBestAIMove(m_currentPlayer);
        
        if (bestMove.to != bestMove.from)
        {
            m_movePath.clear();
            m_movePath.push_back(bestMove.from);
            for (const Position& pos : bestMove.path)
            {
                m_movePath.push_back(pos);
            }
            
            PlayerColor piece = GetPieceAt(bestMove.from);
            SetPieceAt(bestMove.from, PLAYER_NONE);
            SetPieceAt(bestMove.to, piece);
            
            m_stats.totalMoves++;
            m_stats.aiMoves++;
        }
        
        CheckGameOver();
        if (!m_bGameOver)
        {
            NextPlayer();
        }
    }
}

Move CheckersGame::FindBestAIMove(PlayerColor aiPlayer) const
{
    Move bestMove;
    int bestScore = INT_MIN;
    
    std::vector<Position> myPieces;
    for (int y = 0; y < BOARD_SIZE; y++)
    {
        for (int x = 0; x < BOARD_SIZE; x++)
        {
            Position pos(x, y);
            if (GetPieceAt(pos) == aiPlayer)
            {
                myPieces.push_back(pos);
            }
        }
    }
    
    for (const Position& piecePos : myPieces)
    {
        std::vector<Position> validMoves = GetValidMoves(piecePos);
        
        for (const Position& movePos : validMoves)
        {
            std::vector<Position> targetPos = GetPlayerTargetPositions(aiPlayer);
            int minDistance = INT_MAX;
            
            Position targetCenter(8, 8);
            if (!targetPos.empty())
            {
                int sumX = 0, sumY = 0;
                for (const Position& tp : targetPos)
                {
                    sumX += tp.x;
                    sumY += tp.y;
                }
                targetCenter.x = sumX / (int)targetPos.size();
                targetCenter.y = sumY / (int)targetPos.size();
            }
            
            int currentDist = abs(piecePos.x - targetCenter.x) + abs(piecePos.y - targetCenter.y);
            int newDist = abs(movePos.x - targetCenter.x) + abs(movePos.y - targetCenter.y);
            
            int score = currentDist - newDist;
            
            bool isInTarget = IsInTargetArea(movePos, aiPlayer);
            if (isInTarget)
            {
                score += 10;
            }
            
            if (score > bestScore)
            {
                bestScore = score;
                bestMove.from = piecePos;
                bestMove.to = movePos;
                bestMove.path.clear();
                bestMove.path.push_back(movePos);
            }
        }
    }
    
    return bestMove;
}

bool CheckersGame::IsInTargetArea(const Position& pos, PlayerColor player) const
{
    std::vector<Position> targetPos = GetPlayerTargetPositions(player);
    for (const Position& tp : targetPos)
    {
        if (tp == pos)
            return true;
    }
    return false;
}

Position CheckersGame::GetStartPositionForPlayer(PlayerColor player, int index) const
{
    std::vector<Position> positions = GetPlayerStartPositions(player);
    if (index >= 0 && index < (int)positions.size())
        return positions[index];
    return Position(8, 8);
}

Position CheckersGame::GetTargetPositionForPlayer(PlayerColor player, int index) const
{
    std::vector<Position> positions = GetPlayerTargetPositions(player);
    if (index >= 0 && index < (int)positions.size())
        return positions[index];
    return Position(8, 8);
}

PlayerColor CheckersGame::GetNextPlayer(PlayerColor current) const
{
    if (m_activePlayers.empty())
        return PLAYER_NONE;
    
    for (size_t i = 0; i < m_activePlayers.size(); i++)
    {
        if (m_activePlayers[i] == current)
        {
            size_t nextIndex = (i + 1) % m_activePlayers.size();
            return m_activePlayers[nextIndex];
        }
    }
    
    return m_activePlayers[0];
}

COLORREF CheckersGame::GetPlayerColorRef(PlayerColor color) const
{
    switch (color)
    {
    case PLAYER_RED:
        return RGB(255, 0, 0);
    case PLAYER_GREEN:
        return RGB(0, 255, 0);
    case PLAYER_BLUE:
        return RGB(0, 0, 255);
    case PLAYER_YELLOW:
        return RGB(255, 255, 0);
    case PLAYER_PURPLE:
        return RGB(128, 0, 128);
    case PLAYER_ORANGE:
        return RGB(255, 165, 0);
    default:
        return RGB(192, 192, 192);
    }
}

CString CheckersGame::GetPlayerName(PlayerColor color) const
{
    switch (color)
    {
    case PLAYER_RED:
        return _T("Player Red");
    case PLAYER_GREEN:
        return _T("Player Green");
    case PLAYER_BLUE:
        return _T("Player Blue");
    case PLAYER_YELLOW:
        return _T("Player Yellow");
    case PLAYER_PURPLE:
        return _T("Player Purple");
    case PLAYER_ORANGE:
        return _T("Player Orange");
    default:
        return _T("None");
    }
}

COLORREF CheckersGame::GetBackgroundColorRef() const
{
    switch (m_bgColor)
    {
    case BG_WHITE:
        return RGB(255, 255, 255);
    case BG_LIGHTBLUE:
        return RGB(220, 240, 255);
    case BG_LIGHTGREEN:
        return RGB(220, 255, 220);
    case BG_LIGHTGRAY:
        return RGB(240, 240, 240);
    default:
        return RGB(255, 255, 255);
    }
}
