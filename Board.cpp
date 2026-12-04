#include "Board.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "King.h"
#include "Pawn.h"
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
	_board[1] = new Knight(1, 0, Team::Black);
	_board[6] = new Knight(6, 0, Team::Black);
	_board[57] = new Knight(1, 7, Team::White);
	_board[62] = new Knight(6, 7, Team::White);
	_board[2] = new Bishop(2, 0, Team::Black);
	_board[5] = new Bishop(5, 0, Team::Black);
	_board[58] = new Bishop(2, 7, Team::White);
	_board[61] = new Bishop(5, 7, Team::White);
	_board[3] = new Queen(3, 0, Team::Black);
	_board[59] = new Queen(3, 7, Team::White);
	_board[4] = new King(4, 0, Team::Black);
	_board[60] = new King(4, 7, Team::White);
	for (int i = 0; i < 8; i++)
	{
		_board[8 + i] = new Pawn(i, 1, Team::Black);
		_board[48 + i] = new Pawn(i, 6, Team::White);
	}

	_texture.loadFromFile("assets/Figures.png");
}

void Board::HandleEvent(sf::Event& event, sf::RenderWindow& window)
{
	if (event.type == sf::Event::MouseMoved && _showChoice)
	{
		ChoicePanel panel = GetChoicePanel();
		float mouseX = event.mouseMove.x;
		float mouseY = event.mouseMove.y;

		if (mouseX >= panel.x && mouseX < panel.x + panel.step * 4 && mouseY >= panel.y && mouseY < panel.y + panel.step)
			_selectedChoice = (mouseX - panel.x) / panel.step;
		else
			_selectedChoice = -1;
	}
	if (event.type == event.MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
	{
		float mouseX = event.mouseButton.x;
		float mouseY = event.mouseButton.y;

		if (_showChoice && _selectedChoice != -1)
		{
			Figure* target = _board[_choiceY * _widthCountCells + _choiceX];
			if (target != nullptr) delete target;

			int index = _choiceY * _widthCountCells + _choiceX;
			Team team = _choiceY == 0 ? Team::White : Team::Black;
			switch (_selectedChoice)
			{
			case 0:
				_board[index] = new Queen(_choiceX, _choiceY, team);
				break;
			case 1:
				_board[index] = new Rook(_choiceX, _choiceY, team);
				break;
			case 2:
				_board[index] = new Knight(_choiceX, _choiceY, team);
				break;
			case 3:
				_board[index] = new Bishop(_choiceX, _choiceY, team);
				break;
			default:
				break;
			}

			_showChoice = false;
		}
		else if (!_showChoice)
		{
			// Проверяем выход за пределы доски.
			if (mouseX < _offsetX + _offsetCell || mouseX >= _offsetX + _offsetCell + _widthCountCells * _sizeCell ||
				mouseY < _offsetY + _offsetCell || mouseY >= _offsetY + _offsetCell + _heightCountCells * _sizeCell) return;

			// Переводим координаты в клетку на доске.
			int cellX = (mouseX - _offsetX - _offsetCell) / _sizeCell;
			int cellY = (mouseY - _offsetY - _offsetCell) / _sizeCell;

			if (_selectedFigure != nullptr)  // Пытаемся сделать ход если фигура выбрана.
			{
				bool moved = false;

				if (_selectedFigure->GetType() == FigureType::Pawn)  // Пешка.
				{
					Pawn* pawn = dynamic_cast<Pawn*>(_selectedFigure);
					std::pair<int, int> enPassantTarget = pawn->GetEnPassantTarget(_board, _widthCountCells, _heightCountCells, _lastMove);

					// Обычный ход.
					if (_selectedFigure->Goto(_board, _widthCountCells, _heightCountCells, cellX, cellY))
					{
						Figure* target = _board[cellY * _widthCountCells + cellX];
						if (target != nullptr && target != _selectedFigure)
							delete target;

						_board[_selectedY * _widthCountCells + _selectedX] = nullptr;
						_board[cellY * _widthCountCells + cellX] = _selectedFigure;

						if (cellY == 0 || cellY == _heightCountCells - 1)
						{
							_showChoice = true;
							_selectedChoice = -1;
							_choiceX = cellX;
							_choiceY = cellY;
						}

						moved = true;
					}

					// Проходная пешка.
					else if (enPassantTarget == std::pair<int, int>{ cellX, cellY })
					{
						std::pair<int, int> target = pawn->GetEnPassantGoto(_board, _widthCountCells, _heightCountCells, _lastMove);
						if (target != std::pair<int, int>{ -1, -1 })
						{
							delete _board[target.second * _widthCountCells + target.first];
							_board[target.second * _widthCountCells + target.first] = nullptr;

							_board[_selectedY * _widthCountCells + _selectedX] = nullptr;
							_board[cellY * _widthCountCells + cellX] = _selectedFigure;
							pawn->SetPosition(cellX, cellY);

							moved = true;
						}
					}
				}
				else if (_selectedFigure->Goto(_board, _widthCountCells, _heightCountCells, cellX, cellY))
				{
					Figure* target = _board[cellY * _widthCountCells + cellX];
					if (target != nullptr && target != _selectedFigure)
						delete target;

					_board[_selectedY * _widthCountCells + _selectedX] = nullptr;
					_board[cellY * _widthCountCells + cellX] = _selectedFigure;

					moved = true;
				}

				if (moved)
				{
					_lastMove.from = { _selectedX, _selectedY };
					_lastMove.to = { cellX, cellY };
					_lastMove.figureType = _selectedFigure->GetType();

					_selectedFigure = nullptr;
					_selectedX = _selectedY = -1;
					return;
				}
			}  // _selectedFigure != nullptr

			_selectedFigure = _board[cellY * _widthCountCells + cellX];
			if (_selectedFigure != nullptr)
			{
				_selectedX = cellX;
				_selectedY = cellY;
			}
			else
				_selectedX = _selectedY = -1;
		}  // !_showChoice
	}  // event.type == event.MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left
}

void Board::WindowResize(int width, int height)
{
	_sizeBoard = std::min(width, height) * _sizeScale;

	_offsetX = (width - _sizeBoard) / 2.0f;
	_offsetY = (height - _sizeBoard) / 2.0f;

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
				cell.setFillColor(sf::Color{ 240, 217, 181 });
			else
				cell.setFillColor(sf::Color{ 181, 136, 99 });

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

		if (_selectedFigure->GetType() == FigureType::Pawn)  // Проходная пешка.
		{
			Pawn* pawn = dynamic_cast<Pawn*>(_selectedFigure);
			std::pair<int, int> enPassantMove = pawn->GetEnPassantTarget(_board, _widthCountCells, _heightCountCells, _lastMove);

			if (enPassantMove != std::pair<int, int>{ -1, -1 })
			{
				selectedCell.setPosition(enPassantMove.first * _sizeCell + _offsetCell + _offsetX,
					enPassantMove.second * _sizeCell + _offsetCell + _offsetY);
				window.draw(selectedCell);
			}
		}
	}

	for (const Figure* figure : _board)
		if (figure != nullptr)
			figure->Draw(window, _sizeCell, _offsetX + _offsetCell, _offsetY + _offsetCell);

	if (_showChoice)
		DrawChoice(window, _choiceX, _choiceY);
}

void Board::DrawChoice(sf::RenderWindow& window, int x, int y) const
{
	ChoicePanel panel = GetChoicePanel();
	float scale = _sizeCell / 100.0f;
	float sizeFigure = panel.step / 100.0f;
	int height = y != 0 ? 115 : 0;

	sf::RectangleShape backgroundChoice(sf::Vector2f(panel.step * 4, panel.step));
	backgroundChoice.setFillColor(sf::Color(88, 99, 88, 222));
	backgroundChoice.setPosition(panel.x, panel.y);

	sf::Sprite spriteQueen(_texture);
	spriteQueen.setTextureRect(sf::IntRect(115, height, 100, 100));
	spriteQueen.setScale(sf::Vector2f(sizeFigure, sizeFigure));
	spriteQueen.setPosition(panel.x, panel.y);

	sf::Sprite spriteRook(_texture);
	spriteRook.setTextureRect(sf::IntRect(470, height, 100, 100));
	spriteRook.setScale(sf::Vector2f(sizeFigure, sizeFigure));
	spriteRook.setPosition(panel.x + panel.step, panel.y);

	sf::Sprite spriteKnight(_texture);
	spriteKnight.setTextureRect(sf::IntRect(350, height, 100, 100));
	spriteKnight.setScale(sf::Vector2f(sizeFigure, sizeFigure));
	spriteKnight.setPosition(panel.x + panel.step * 2, panel.y);

	sf::Sprite spriteBishop(_texture);
	spriteBishop.setTextureRect(sf::IntRect(233, height, 100, 100));
	spriteBishop.setScale(sf::Vector2f(sizeFigure, sizeFigure));
	spriteBishop.setPosition(panel.x + panel.step * 3, panel.y);

	window.draw(backgroundChoice);
	window.draw(spriteQueen);
	window.draw(spriteRook);
	window.draw(spriteKnight);
	window.draw(spriteBishop);

	if (_selectedChoice >= 0 && _selectedChoice < 4)
	{
		sf::RectangleShape highlight(sf::Vector2f(panel.step, panel.step));
		highlight.setPosition(panel.x + panel.step * _selectedChoice, panel.y);
		highlight.setFillColor(sf::Color(0, 0, 0, 120));
		window.draw(highlight);
	}
}

Board::ChoicePanel Board::GetChoicePanel() const
{
	float scale = _sizeCell / 100.0f;
	ChoicePanel panel{};
	panel.x = _choiceX * _sizeCell + _offsetX + _offsetCell * 5;
	panel.y = _choiceY * _sizeCell + _offsetY - _offsetCell * 2;
	panel.step = _sizeCell * scale;
	return panel;
}