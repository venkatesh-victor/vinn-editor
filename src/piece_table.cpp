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

  Piece initial_piece { Source::Original, 0, this->original.length() };
  this->pieces.push_back(initial_piece);
}

void PieceTable::insertChar(std::size_t pos, char character)
{
  this->add.push_back(character);

  std::size_t current_pos { 0 };
  for (std::size_t i { 0 }; i < this->pieces.size(); i++)
  {
    if (current_pos >= pos)
    {
      std::size_t offset_in_piece = pos - current_pos;
      
      // Cursor is at the start of the piece.
      if (offset_in_piece == 0)
      {
        if (i > 0 &&
            this->pieces[i - 1].source == Source::Add &&
            this->pieces[i - 1].start + this->pieces[i - 1].length == this->add.size())
        {
          this->pieces[i - 1].length += 1;
        }
        else 
        {
          Piece new_piece { Source::Add, this->add.size(), 1};
          this->pieces.insert(this->pieces.begin() + i, new_piece);
        }
      }

      // Cursor is at the end of the piece.
      else if (offset_in_piece == this->pieces[i].length)
      {
        if (this->pieces[i].source == Source::Add &&
            this->pieces[i].start + this->pieces[i].length == this->add.size())
        {
          this->pieces[i].length += 1;
        }
        else
        {
          Piece new_piece { Source::Add, this->add.size(), 1 };
          this->pieces.insert(this->pieces.begin() + i + 1, new_piece);
        }
      }

      // Cursor is at the middle of the piece.
      else 
      {
        Piece left  { this->pieces[i].source, this->pieces[i].start, offset_in_piece };
        Piece right { this->pieces[i].source, this->pieces[i].start + offset_in_piece, this->pieces[i].length - offset_in_piece };
        Piece new_piece { Source::Add, this->add.size(), 1 };

        this->pieces[i] = left;
        this->pieces.insert(this->pieces.begin() + i + 1, new_piece);
        this->pieces.insert(this->pieces.begin() + i + 2, right);
      }

      return;
    }

    current_pos += this->pieces[i].length;
  }
}

void PieceTable::deleteChar(std::size_t pos)
{
  std::size_t current_pos { 0 };
  for (std::size_t i { 0 }; i < this->pieces.size(); i++)
  {
    if (current_pos >= pos)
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
      else if (offset_in_piece == this->pieces[i].length)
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
