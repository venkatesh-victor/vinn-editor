#ifndef __PIECE_TABLE_H
#define __PIECE_TABLE_H

#include <string>
#include <vector>
#include <stddef.h>
#include <cstddef>
#include <cstdint>

// Original : "Hello World"
// Add      : "Big !"

// • [0] { buffer: Original, start: 0, length: 6 } → "Hello "
// • [1] { buffer: Add,      start: 0, length: 4 } → "Big "
// • [2] { buffer: Original, start: 6, length: 5 } → "World"
// • [3] { buffer: Add,      start: 4, length: 1 } → "!"

enum class Source : std::uint8_t
{
  Original,
  Add,
};

class Piece
{
public:
  Source source;
  std::size_t start;
  std::size_t length;

  Piece(Source source, std::size_t start, std::size_t length);
};

class PieceTable
{
private:
  std::string original;
  std::string add;
  std::vector<Piece> pieces;

public:
  PieceTable(const char* file_name);
  void insertChar(std::size_t pos, char character);
  void deleteChar(std::size_t pos);
};

#endif

