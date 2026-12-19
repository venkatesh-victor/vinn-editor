#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "piece_table.h"

Piece::Piece(Source source, std::size_t start, std::size_t length)
  : source { source },
    start  { start },
    length { length }
{}

PieceTable::PieceTable(const char* file_name)
{
  std::ifstream file { file_name };

  if (!file.is_open())
    std::cerr << "Unable to open the file" << '\n';

  std::ostringstream file_string;
  file_string << file.rdbuf();
  this->original = file_string.str();
  this->add = "";

  if (this->original.empty())
    this->original = "";

  Piece initial_piece { Source::Original, 0, this->original.length() };
  this->pieces.push_back(initial_piece);
}

void PieceTable::insertChar(const std::size_t line_index, const std::size_t column_index, const char ch)
{
  this->insertChar(this->getPosFromLineColumn(line_index, column_index), ch);
}

void PieceTable::deleteChar(const std::size_t line_index, const std::size_t column_index)
{
  this->deleteChar(this->getPosFromLineColumn(line_index, column_index));
}

// NOTE: Need to optimize this. Every time a char is inserted it goes through every pieces of the table.
void PieceTable::insertChar(const std::size_t pos, const char character)
{
  std::size_t add_start { this->add.size() };
  this->add.push_back(character);

  std::size_t current_pos { 0 };
  for (std::size_t i { 0 }; i < this->pieces.size(); i++)
  {
    if (current_pos + this->pieces[i].length >= pos)
    {
      std::size_t offset_in_piece = pos - current_pos;
      
      // Cursor is at the start of the piece.
      if (offset_in_piece == 0)
      {
        if (i > 0 &&
            this->pieces[i - 1].source == Source::Add &&
            this->pieces[i - 1].start + this->pieces[i - 1].length == add_start)
        {
          this->pieces[i - 1].length += 1;
        }
        else 
        {
          Piece new_piece { Source::Add, add_start, 1};
          this->pieces.insert(this->pieces.begin() + i, new_piece);
        }
      }

      // Cursor is at the end of the piece.
      else if (offset_in_piece == this->pieces[i].length)
      {
        if (this->pieces[i].source == Source::Add &&
            this->pieces[i].start + this->pieces[i].length == add_start)
        {
          this->pieces[i].length += 1;
        }
        else
        {
          Piece new_piece { Source::Add, add_start, 1 };
          this->pieces.insert(this->pieces.begin() + i + 1, new_piece);
        }
      }

      // Cursor is at the middle of the piece.
      else 
      {
        Piece left  { this->pieces[i].source, this->pieces[i].start, offset_in_piece };
        Piece right { this->pieces[i].source, this->pieces[i].start + offset_in_piece, this->pieces[i].length - offset_in_piece };
        Piece new_piece { Source::Add, add_start, 1 };

        this->pieces[i] = left;
        this->pieces.insert(this->pieces.begin() + i + 1, new_piece);
        this->pieces.insert(this->pieces.begin() + i + 2, right);
      }

      return;
    }

    current_pos += this->pieces[i].length;
  }
}

// NOTE: Need to optimize this. every time  a char is deleted, it goes through every pieces of the table.
void PieceTable::deleteChar(const std::size_t pos)
{
  std::size_t current_pos { 0 };
  for (std::size_t i { 0 }; i < this->pieces.size(); i++)
  {
    if (current_pos + this->pieces[i].length > pos)
    {
      std::size_t offset_in_piece = pos - current_pos;

      // the piece only has one char
      if (this->pieces[i].length == 1)
      {
        this->pieces.erase(this->pieces.begin() + i);
        return;
      }
      
      // Cursor at the start of the piece.
      if (offset_in_piece == 0)
      {
        this->pieces[i].start  += 1;
        this->pieces[i].length -= 1;
      }

      // Cursor at the end of the piece.
      else if (offset_in_piece == this->pieces[i].length - 1)
      {
        this->pieces[i].length -= 1;
      }

      // Cursor at the middle of the piece.
      else 
      {
        Piece left  { this->pieces[i].source, this->pieces[i].start, offset_in_piece };
        Piece right { this->pieces[i].source, this->pieces[i].start + offset_in_piece + 1, this->pieces[i].length - offset_in_piece - 1 };
        this->pieces[i] = left;
        this->pieces.insert(this->pieces.begin() + i + 1, right);
      }

      return;
    }

    current_pos += this->pieces[i].length;
  }
}

std::size_t PieceTable::getLineCount() const
{
  std::size_t line_count { 1 };
  for (const auto& piece : this->pieces)
  {
    line_count += getNumberOfLinesInPiece(piece);
  }

  return line_count;
}

std::size_t PieceTable::getNumberOfLinesInPiece(const Piece& piece) const
{
  std::size_t line_count { 0 };
  const std::string& buffer { (piece.source == Source::Add) ? this->add : this->original };

  for (std::size_t i { 0 }; i < piece.length; i++)
  {
    if (buffer[piece.start + i] == '\n')
      line_count += 1;
  }

  return line_count;
}

// NOTE: Is this inefficent? it is giving a new string object instead of a string reference.
std::string PieceTable::getLine(std::size_t target_line) const
{
  std::string result {};
  std::size_t current_line { 0 };

  for (const auto& piece : this->pieces)
  {
    const std::string& buffer { (piece.source == Source::Add) ? this->add : this->original };

    for (std::size_t i { 0 }; i < piece.length; i++)
    {
      char ch = buffer[piece.start + i];

      if (current_line < target_line)
      {
        if (ch == '\n')
          current_line += 1;
      }
      else
      {
        if (current_line == target_line)
        {
          if (ch == '\n')
            return result;

          if (ch != '\r')
            result.push_back(ch);
        }
      }
    }
  }

  return result;
}

std::size_t PieceTable::getMaxLineLength()
{
  std::size_t max_len     { 0 };
  std::size_t current_len { 0 };

  for (const auto& piece : this->pieces)
  {
    const std::string& buffer { (piece.source == Source::Add) ? this->add : this->original };

    for (std::size_t i { 0 }; i < piece.length; i++)
    {
      char ch = buffer[piece.start + i];

      if (ch == '\n')
      {
        max_len = std::max(max_len, current_len);
        current_len = 0;
      }

      else if (ch != '\r')
      {
        current_len += 1;
      }
    }
  }

  return std::max(max_len, current_len);
}

std::size_t PieceTable::getPosFromLineColumn(std::size_t target_line, std::size_t target_col) const
{
  std::size_t current_pos  { 0 };
  std::size_t current_line { 0 };
  std::size_t current_col  { 0 };

  for (const auto& piece : this->pieces)
  {
    const std::string& buffer { (piece.source == Source::Add) ? this->add : this->original };

    for (std::size_t i { 0 }; i < piece.length; i++)
    {
      if (current_line == target_line && current_col == target_col)
        return current_pos;

      char ch { buffer[piece.start + i] };
      if (ch == '\n')
      {
        current_line += 1;
        current_col   = 0;
      }

      else if (ch != '\r')
      {
        current_col += 1;
      }

      current_pos += 1;
    }
  }

  return current_pos;
}
