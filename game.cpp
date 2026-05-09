#include <cstddef>
#include <cstdint>
#include <vector>
enum class Color : uint8_t {
  White,
  Black,
};
struct CastlingRights {
  bool whiteCanCastleKingSide;
  bool whiteCanCastleQueenSide;
  bool blackCanCastleKingSide;
  bool blackCanCastleQueenSide;
};
struct PiecesPosition {
  uint64_t pawns;
  uint64_t rooks;
  uint64_t bishops;
  uint64_t knights;
  uint64_t king;
  uint64_t queen;
};
struct AuxiliaryPositions {
  uint64_t occupied;
  uint64_t white_occupied;
  uint64_t black_occupied;
};
struct GameState {
  PiecesPosition whitePiecesPosition;
  PiecesPosition blackPiecesPosition;
  Color side_to_move;
  uint16_t enPassantTarget;
  uint8_t numberOfHalfMoves;
  uint8_t halfMovesSincePawnMoveOrCapture;
  CastlingRights castlingRights;
};

struct AvailableMove {
  GameState gameStateAfterMove;
  char move[3];
};

GameState *basePosition(void) {
  GameState *emptyGameState = new GameState();

  emptyGameState->side_to_move = Color::White;
  emptyGameState->numberOfHalfMoves = 0;
  emptyGameState->enPassantTarget = 99;
  emptyGameState->halfMovesSincePawnMoveOrCapture = 0;

  emptyGameState->castlingRights.whiteCanCastleKingSide = true;
  emptyGameState->castlingRights.whiteCanCastleQueenSide = true;
  emptyGameState->castlingRights.blackCanCastleKingSide = true;
  emptyGameState->castlingRights.blackCanCastleQueenSide = true;

  emptyGameState->whitePiecesPosition.pawns = 0xFF00;
  emptyGameState->whitePiecesPosition.rooks = 0x81;
  emptyGameState->whitePiecesPosition.knights = 0x42;
  emptyGameState->whitePiecesPosition.bishops = 0x24;
  emptyGameState->whitePiecesPosition.queen = 0x8;
  emptyGameState->whitePiecesPosition.king = 0x10;

  emptyGameState->blackPiecesPosition.pawns = 0xFF00ULL << 40;
  emptyGameState->blackPiecesPosition.rooks = 0x81ULL << 56;
  emptyGameState->blackPiecesPosition.knights = 0x42ULL << 56;
  emptyGameState->blackPiecesPosition.bishops = 0x24ULL << 56;
  emptyGameState->blackPiecesPosition.queen = 0x8ULL << 56;
  emptyGameState->blackPiecesPosition.king = 0x10ULL << 56;

  return emptyGameState;
}

std::vector<AvailableMove> getAllPossible(GameState *initialGameState) {}
