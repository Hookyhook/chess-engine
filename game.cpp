#include <bit>
#include <cstdint>
#include <string>
#include <vector>


enum class Color : bool {
  White,
  Black 
};

constexpr Color operator!(Color c) {
    return static_cast<Color>(!static_cast<bool>(c));
}

enum class Piece : uint8_t {
  Pawn,
  Rook,
  Bishop,
  Knight,
  King,
  Queen
};

struct Bitboard {
  uint64_t bits = 0;

  constexpr Bitboard() = default;
  constexpr Bitboard(uint64_t bits) : bits(bits) {}

  static constexpr uint64_t notAFile = 0xFEFEFEFEFEFEFEFEULL;
  static constexpr uint64_t notHFile = 0x7F7F7F7F7F7F7F7FULL;

  constexpr Bitboard operator|(Bitboard other) const { return bits | other.bits; }
  constexpr Bitboard operator&(Bitboard other) const { return bits & other.bits; }
  constexpr Bitboard operator^(Bitboard other) const { return bits ^ other.bits; }
  constexpr Bitboard operator~() const { return ~bits; }
  constexpr Bitboard operator<<(int shift) const { return bits << shift; }
  constexpr Bitboard operator>>(int shift) const { return bits >> shift; }

  constexpr Bitboard &operator|=(Bitboard other) {
    bits |= other.bits;
    return *this;
  }
  constexpr Bitboard &operator&=(Bitboard other) {
    bits &= other.bits;
    return *this;
  }
  constexpr Bitboard &operator^=(Bitboard other) {
    bits ^= other.bits;
    return *this;
  }

  constexpr bool operator==(Bitboard other) const { return bits == other.bits; }
  constexpr bool operator!=(Bitboard other) const { return bits != other.bits; }
  constexpr explicit operator bool() const { return bits != 0; }

  constexpr Bitboard moveNorth() const { return bits << 8; }
  constexpr Bitboard moveSouth() const { return bits >> 8; }
  constexpr Bitboard moveEast() const { return (bits & notHFile) << 1; }
  constexpr Bitboard moveWest() const { return (bits & notAFile) >> 1; }

  constexpr int popcount() const { return std::popcount(bits); }

   
};

struct Square {
  uint8_t index;

  std::string toString() const {
    char file = 'a' + index % 8;
    char rank = '1' + index / 8;
    return {file, rank};
  }

  constexpr Square() : index(0) {}

  constexpr explicit Square(Bitboard mask)
      : index(static_cast<uint8_t>(std::countr_zero(mask.bits))) {}

  constexpr std::vector<Square> fromBitboard(Bitboard bitBoard) {
    std::vector<Square> squares;
    while (bitBoard) {
      int lowestBit = std::countr_zero(bitBoard.bits);
      bitBoard ^= (1 << lowestBit);
      squares.push_back(Square{static_cast<uint8_t>(lowestBit)});
    }
    return squares;
  }
};


struct CastlingRights {
  bool whiteCanCastleKingSide;
  bool whiteCanCastleQueenSide;
  bool blackCanCastleKingSide;
  bool blackCanCastleQueenSide;
};
struct PiecesPosition {
  Bitboard pawns;
  Bitboard rooks;
  Bitboard bishops;
  Bitboard knights;
  Bitboard king;
  Bitboard queen;

  Bitboard occupied() const {
    return pawns | rooks | bishops | knights | king | queen;
  }
};
struct AuxiliaryPositions {
  Bitboard occupied;
  Bitboard side_to_move_occupied;
  Bitboard side_not_to_move_occupied;
};
struct GameState {
  PiecesPosition whitePiecesPosition;
  PiecesPosition blackPiecesPosition;
  Color side_to_move;
  uint16_t enPassantTarget;
  uint8_t numberOfHalfMoves;
  uint8_t halfMovesSincePawnMoveOrCapture;
  CastlingRights castlingRights;

  PiecesPosition getPiecesPositionOfSideToMove() const {
    return side_to_move == Color::White ? whitePiecesPosition : blackPiecesPosition;
  }

  PiecesPosition getPiecesPositionOfSideNotToMove() const {
    return side_to_move == Color::White ? blackPiecesPosition : whitePiecesPosition;
  }

  void flipSideToMove() {
    side_to_move = !side_to_move;
  }

  bool sideToMoveCanCastleKingSide() {
    return side_to_move == Color::White ? castlingRights.whiteCanCastleKingSide : castlingRights.blackCanCastleKingSide;
  }

  void disableCastlingKingSideOfSideToMove() {
    if (side_to_move == Color::White) {
      castlingRights.whiteCanCastleKingSide = false;
    } else {
      castlingRights.blackCanCastleKingSide = false;
    }
  }

  void disableCastlingQueenSideOfSideToMove() {
    if (side_to_move == Color::White) {
      castlingRights.whiteCanCastleQueenSide = false;
    } else {
      castlingRights.blackCanCastleQueenSide = false;
    }
  }
};

struct Move {
  GameState gameStateAfter;
  Square targetSquare;
  Square sourceSquare;
};

struct PossibleMoves {
  bool checkMate;
  bool draw;
  Move moves[];
};

GameState basePosition() {
  GameState emptyGameState;

  emptyGameState.side_to_move = Color::White;
  emptyGameState.numberOfHalfMoves = 0;
  emptyGameState.enPassantTarget = 99;
  emptyGameState.halfMovesSincePawnMoveOrCapture = 0;

  emptyGameState.castlingRights.whiteCanCastleKingSide = true;
  emptyGameState.castlingRights.whiteCanCastleQueenSide = true;
  emptyGameState.castlingRights.blackCanCastleKingSide = true;
  emptyGameState.castlingRights.blackCanCastleQueenSide = true;

  emptyGameState.whitePiecesPosition.pawns = 0xFF00;
  emptyGameState.whitePiecesPosition.rooks = 0x81;
  emptyGameState.whitePiecesPosition.knights = 0x42;
  emptyGameState.whitePiecesPosition.bishops = 0x24;
  emptyGameState.whitePiecesPosition.queen = 0x8;
  emptyGameState.whitePiecesPosition.king = 0x10;

  emptyGameState.blackPiecesPosition.pawns = 0xFF00ULL << 40;
  emptyGameState.blackPiecesPosition.rooks = 0x81ULL << 56;
  emptyGameState.blackPiecesPosition.knights = 0x42ULL << 56;
  emptyGameState.blackPiecesPosition.bishops = 0x24ULL << 56;
  emptyGameState.blackPiecesPosition.queen = 0x8ULL << 56;
  emptyGameState.blackPiecesPosition.king = 0x10ULL << 56;

  return emptyGameState;
}

void buildAuxiliaryPositions(AuxiliaryPositions &auxiliaryPositions,
                             const GameState &gameState) {
  auxiliaryPositions.side_to_move_occupied =
      gameState.getPiecesPositionOfSideToMove().occupied();
  auxiliaryPositions.side_not_to_move_occupied =
      gameState.getPiecesPositionOfSideNotToMove().occupied();
  auxiliaryPositions.occupied = auxiliaryPositions.side_to_move_occupied |
                                auxiliaryPositions.side_not_to_move_occupied;
}

PossibleMoves getAllPossibleMoves(const GameState &initialGameState) {
  AuxiliaryPositions auxiliaryPositions;

  buildAuxiliaryPositions(auxiliaryPositions, initialGameState);

  return {};
}

std::vector<Move> getPotentialKingMoves(const GameState& gameState) {
    std::vector<Move> moves;
    const Bitboard king = gameState.getPiecesPositionOfSideToMove().king;
    const Square from = Square(king);

    auto addMove = [&](Bitboard target) {
        if (!target) return;
        GameState after = gameState;
        after.getPiecesPositionOfSideToMove().king = target;
        after.disableCastlingKingSideOfSideToMove();
        after.disableCastlingQueenSideOfSideToMove();
        after.side_to_move = !after.side_to_move;
        moves.push_back(Move{gameState, from, Square(target)});
    };

    for (Bitboard t : {king.moveNorth(), king.moveSouth(), king.moveEast(), king.moveWest(),
                       king.moveNorth().moveEast(), king.moveNorth().moveWest(),
                       king.moveSouth().moveEast(), king.moveSouth().moveWest()})
        addMove(t);

    return moves;
}

std::vector<Move> getPotentialRookMoves(const GameState& gameState) {
    std::vector<Move> moves;
    const Bitboard king = gameState.getPiecesPositionOfSideToMove().rooks;
    const Square from = Square(king);

    auto addMove = [&](Bitboard target) {
        if (!target) return;
        GameState after = gameState;
        after.getPiecesPositionOfSideToMove().king = target;
        after.disableCastlingKingSideOfSideToMove();
        after.disableCastlingQueenSideOfSideToMove();
        after.side_to_move = !after.side_to_move;
        moves.push_back(Move{gameState, from, Square(target)});
    };

    for (Bitboard t : {king.moveNorth(), king.moveSouth(), king.moveEast(), king.moveWest(),
                       king.moveNorth().moveEast(), king.moveNorth().moveWest(),
                       king.moveSouth().moveEast(), king.moveSouth().moveWest()})
        addMove(t);

    return moves;
}


bool isCheck(const GameState &gameState) {
  //TODO
  return false;
}


int main() {
  GameState initialGameState = basePosition();
  PossibleMoves possibleMoves = getAllPossibleMoves(initialGameState);
  return 0;
}
