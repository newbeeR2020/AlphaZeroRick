#include <vector>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <pybind11/pybind11.h>
#include <pybind11/numpy.h>
#include <pybind11/stl.h>

namespace py = pybind11;

struct Move {
    uint16_t data;

    inline int from() const {return data>>10;};
    inline int to() const {return (data>>4)&0x3F};
    inline int promo() const {return data&0x0F}; //0=NULL, 1=queen, 2=rook, 3=bishop, 4=knight

    Move(int f, int t, int p=0):data((f<<10)|(t<<4)|p) {}
}
// 0=White, 1=Black
// Piece types: 0=Pawn, 1=Knight, 2=Bishop, 3=Rook, 4=Queen, 5=King
struct Board {
    uint64_t pieces[2][6]; // [color][piece_type]
    uint64_t occupied[2];  // [color] (all pieces combined for convenience)
    int turn;              // 0 or 1
    
    // 定数プレーン用情報
    bool castling_rights[2][2]; // [color][king/queen_side]
    int rule50_count;
    int total_move_count;
    
    std::vector<Move> generate_legal_moves() const { //legal moves for white
            std::vector<Move> moves;
            //pawn
            pieces[0][0]<<3;

            return moves;
        }
};

// ヘルパー：ビットボードの特定位置(sq)が1か0かチェック
inline float get_bit(uint64_t bb, int sq) {
    return (bb & (1ULL << sq)) ? 1.0f : 0.0f;
}