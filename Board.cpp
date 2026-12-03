#include "Board.h"
#include "Figure.h"
#include "Rook.h"
#include <algorithm>

Board::~Board() { for (Figure* figure : _board) delete figure; }

void Board::InitChess()
{
	_widthCountCells = _heightCountCells = 8;
	_offsetCell = 15;

	// Инициализация поля.
	for (int i = 0; i < 64; i++)
		_board.push_back(nullptr);

	// Инициализация фигур.
	_board[0] = new Rook(0, 0, Team::Black);
	_board[7] = new Rook(7, 0, Team::Black);
	_board[56] = new Rook(0, 7, Team::White);
	_board[63] = new Rook(7, 7, Team::White);
}

void Board::HandleEvent(sf::Event& event, sf::RenderWindow& window)
{
	if (event.type == event.MouseButtonPressed)
	{
		if (event.mouseButton.button == sf::Mouse::Left)
		{
			float mouseX = event.mouseButton.x;
			float mouseY = event.mouseButton.y;

			// Проверяем выход за пределы доски.
			if (mouseX < _offsetX + _offsetCell || mouseX >= _offsetX + _offsetCell + _widthCountCells * _sizeCell ||
				mouseY < _offsetY + _offsetCell || mouseY >= _offsetY + _offsetCell + _heightCountCells * _sizeCell) return;

			// Переводим координаты в клетку на доске.
			int cellX = (mouseX - _offsetX - _offsetCell) / _sizeCell;
			int cellY = (mouseY - _offsetY - _offsetCell) / _sizeCell;

			if (_selectedFigure != nullptr)  // Пытаемся сделать ход если фигура выбрана.
			{
				if (_selectedFigure->Goto(_board, _widthCountCells, _heightCountCells, cellX, cellY))
				{
					// Меняем фигуру на самой доске.
					_board[_selectedY * _widthCountCells + _selectedX] = nullptr;
					_board[cellY * _widthCountCells + cellX] = _selectedFigure;

					_selectedFigure = nullptr;
					_selectedX = _selectedY = -1;
					return;
				}
			}

			_selectedFigure = _board[cellY * _widthCountCells + cellX];
			if (_selectedFigure != nullptr)
			{
				_selectedX = cellX;
				_selectedY = cellY;
			}
			else
				_selectedX = _selectedY = -1;
		}

	}
}

void Board::WindowResize(int width, int height)
{
	_sizeBoard = std::min(width, height) * _sizeScale;

	_offsetX = (width - _sizeBoard) / 2;
	_offsetY = (height - _sizeBoard) / 2;

	_sizeCell = std::min(_sizeBoard / _widthCountCells, _sizeBoard / _heightCountCells);
}

void Board::Draw(sf::RenderWindow& window) const
{
	sf::RectangleShape background(sf::Vector2f(_sizeBoard + _offsetCell * 2, _sizeBoard + _offsetCell * 2));
	background.setPosition(_offsetX, _offsetY);
	background.setFillColor(sf::Color(77, 77, 77));
	window.draw(background);

	sf::RectangleShape cell(sf::Vector2f(_sizeCell, _sizeCell));

	for (int y = 0; y < _heightCountCells; y++)
		for (int x = 0; x < _widthCountCells; x++)
		{
			if ((x + y) % 2 == 1)
				cell.setFillColor(_lightColor);
			else
				cell.setFillColor(_darkColor);

			cell.setPosition(x * _sizeCell + _offsetCell + _offsetX, y * _sizeCell + _offsetCell + _offsetY);
			window.draw(cell);
		}

	if (_selectedFigure != nullptr)
	{
		sf::RectangleShape selectedCell(sf::Vector2f(_sizeCell, _sizeCell));
		selectedCell.setFillColor(sf::Color(30, 200, 30, 50));
		selectedCell.setPosition(_selectedX * _sizeCell + _offsetCell + _offsetX, _selectedY * _sizeCell + _offsetCell + _offsetY);
		window.draw(selectedCell);

		std::vector<std::pair<int, int>> moves = _selectedFigure->GetPossibleMoves(_board, _widthCountCells, _heightCountCells);

		for (const std::pair<int, int>& move : moves)
		{
			selectedCell.setPosition(move.first * _sizeCell + _offsetCell + _offsetX, move.second * _sizeCell + _offsetCell + _offsetY);
			window.draw(selectedCell);
		}
	}

	for (const Figure* figure : _board)
		if (figure != nullptr)
			figure->Draw(window, _sizeCell, _offsetX + _offsetCell, _offsetY + _offsetCell);
}