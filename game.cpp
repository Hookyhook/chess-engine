#include <cstddef>
#include <cstdint>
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
};
struct GameState {
  PiecesPosition whitePiecesPosition;
  PiecesPosition blackPiecesPosition;
  AuxiliaryPositions auxilaryPositions;
  Color side_to_move;
  uint16_t enPassantTarget;
  uint8_t numberOfHalfMoves;
  uint8_t halfMovesSincePawnMoveOrCapture;
  CastlingRights castlingRights;
};

GameState *basePosition(void) {
  GameState *emptyGameState = new GameState();

  if (emptyGameState == nullptr) {
    return nullptr;
  }

  emptyGameState->side_to_move = Color::White;
  emptyGameState->numberOfHalfMoves = 0;
  emptyGameState->enPassantTarget = 99;
  emptyGameState->halfMovesSincePawnMoveOrCapture = 0;
  emptyGameState->castlingRights.whiteCanCastleKingSide = true;
  emptyGameState->castlingRights.whiteCanCastleQueenSide = true;
  emptyGameState->castlingRights.blackCanCastleKingSide = true;
  emptyGameState->castlingRights.blackCanCastleQueenSide = true;

  return emptyGameState;
}
