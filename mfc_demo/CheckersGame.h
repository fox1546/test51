#pragma once
#include <vector>
#include <list>

#define BOARD_SIZE 17
#define CELL_SIZE 30
#define PIECE_RADIUS 12

enum GameMode
{
    MODE_PLAYER = 0,
    MODE_AI = 1
};

enum PlayerColor
{
    PLAYER_NONE = 0,
    PLAYER_RED = 1,
    PLAYER_GREEN = 2,
    PLAYER_BLUE = 3,
    PLAYER_YELLOW = 4,
    PLAYER_PURPLE = 5,
    PLAYER_ORANGE = 6
};

enum BackgroundColor
{
    BG_WHITE = 0,
    BG_LIGHTBLUE = 1,
    BG_LIGHTGREEN = 2,
    BG_LIGHTGRAY = 3
};

struct Position
{
    int x;
    int y;
    Position() : x(0), y(0) {}
    Position(int x_, int y_) : x(x_), y(y_) {}
    bool operator==(const Position& other) const
    {
        return x == other.x && y == other.y;
    }
    bool operator!=(const Position& other) const
    {
        return !(*this == other);
    }
};

struct Move
{
    Position from;
    Position to;
    std::list<Position> path;
    bool isJump;
    Move() : isJump(false) {}
};

struct GameStats
{
    int totalMoves;
    int currentPlayerMoves;
    int aiMoves;
    int playerMoves;
    GameStats() : totalMoves(0), currentPlayerMoves(0), aiMoves(0), playerMoves(0) {}
};

class CheckersGame
{
public:
    CheckersGame();
    ~CheckersGame();

    void Initialize(int playerCount, GameMode mode, BackgroundColor bgColor);
    void ResetGame();

    bool IsValidPosition(const Position& pos) const;
    bool IsOccupied(const Position& pos) const;
    PlayerColor GetPieceAt(const Position& pos) const;
    void SetPieceAt(const Position& pos, PlayerColor color);

    bool IsGameStarted() const { return m_bGameStarted; }
    bool IsGameOver() const { return m_bGameOver; }
    PlayerColor GetCurrentPlayer() const { return m_currentPlayer; }
    PlayerColor GetWinner() const { return m_winner; }
    int GetPlayerCount() const { return m_playerCount; }
    GameMode GetGameMode() const { return m_gameMode; }
    BackgroundColor GetBackgroundColor() const { return m_bgColor; }
    COLORREF GetBackgroundColorRef() const;

    bool CanSelectPiece(const Position& pos) const;
    bool SelectPiece(const Position& pos);
    void DeselectPiece();
    bool IsPieceSelected() const { return m_bPieceSelected; }
    Position GetSelectedPosition() const { return m_selectedPos; }

    std::vector<Position> GetValidMoves(const Position& pos) const;
    bool CanMoveTo(const Position& from, const Position& to) const;
    bool MovePiece(const Position& from, const Position& to);

    void FindAllJumps(const Position& pos, std::list<Position>& path, std::vector<Move>& moves) const;
    std::vector<Move> GetAllJumps(const Position& pos) const;

    void NextPlayer();
    bool CheckWinCondition(PlayerColor player) const;
    void CheckGameOver();

    void ExecuteAI();
    Move FindBestAIMove(PlayerColor aiPlayer) const;

    Position GetStartPositionForPlayer(PlayerColor player, int index) const;
    Position GetTargetPositionForPlayer(PlayerColor player, int index) const;
    PlayerColor GetNextPlayer(PlayerColor current) const;

    COLORREF GetPlayerColorRef(PlayerColor color) const;
    CString GetPlayerName(PlayerColor color) const;

    const GameStats& GetStats() const { return m_stats; }

    std::vector<Position> GetMovePath() const { return m_movePath; }
    bool IsAnimatingMove() const { return m_bAnimatingMove; }
    void SetAnimatingMove(bool b) { m_bAnimatingMove = b; }
    void SetMovePath(const std::vector<Position>& path) { m_movePath = path; }

private:
    bool m_bGameStarted;
    bool m_bGameOver;
    int m_playerCount;
    GameMode m_gameMode;
    BackgroundColor m_bgColor;
    PlayerColor m_currentPlayer;
    PlayerColor m_winner;

    PlayerColor m_board[BOARD_SIZE][BOARD_SIZE];

    bool m_bPieceSelected;
    Position m_selectedPos;

    GameStats m_stats;

    std::vector<Position> m_movePath;
    bool m_bAnimatingMove;

    std::vector<PlayerColor> m_activePlayers;

    void InitializeBoard();
    void PlacePlayerPieces(PlayerColor player, const std::vector<Position>& positions);
    std::vector<Position> GetPlayerStartPositions(PlayerColor player) const;
    std::vector<Position> GetPlayerTargetPositions(PlayerColor player) const;

    bool IsAdjacent(const Position& pos1, const Position& pos2) const;
    bool CanJumpOver(const Position& from, const Position& to, Position& landing) const;
    bool IsInTargetArea(const Position& pos, PlayerColor player) const;
};
