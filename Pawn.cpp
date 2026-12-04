#include "Pawn.h"
#include <cmath>

Pawn::Pawn(int posX, int posY, Team team) : Figure(posX, posY, team)
{
	_texture.loadFromFile("assets/Figures.png");
	_sprite.setTexture(_texture);
	if (_team == Team::Black)
		_sprite.setTextureRect(sf::IntRect(585, 120, 84, 100));
	else
		_sprite.setTextureRect(sf::IntRect(585, 3, 84, 100));
	_type = FigureType::Pawn;
}

bool Pawn::Goto(const std::vector<Figure*>& board, int width, int height, int x, int y)
{
	std::vector<std::pair<int, int>> moves = GetPossibleMoves(board, width, height);

	for (const std::pair<int, int>& move : moves)
	{
		if (move.first == x && move.second == y)
		{
			_posX = x;
			_posY = y;
			_isFirstMove = false;

			return true;
		}
	}

	return false;
}

std::vector<std::pair<int, int>> Pawn::GetPossibleMoves(const std::vector<Figure*>& board, int width, int height) const
{
	std::vector<std::pair<int, int>> moves;
	int direction = _team == Team::White ? -1 : 1;
	int newY = _posY + direction;

	if (_isFirstMove)
		if (board[(_posY + direction * 2) * width + _posX] == nullptr && board[newY * width + _posX] == nullptr)
			moves.push_back({ _posX, _posY + direction * 2 });

	if (newY >= 0 && newY < height)
	{
		if (board[newY * width + _posX] == nullptr)
			moves.push_back({ _posX, newY });

		int newX = _posX + 1;
		int possibleMove = newY * width + newX;
		if (newX >= 0 && newX < width && newY >= 0 && newY < height && board[possibleMove] != nullptr &&
			board[possibleMove]->GetTeam() != _team && board[possibleMove]->GetType() != FigureType::King)
		{
			moves.push_back({ newX, newY });
		}
		newX = _posX - 1;
		possibleMove = newY * width + newX;
		if (newX >= 0 && newX < width && newY >= 0 && newY < height && board[possibleMove] != nullptr &&
			board[possibleMove]->GetTeam() != _team && board[possibleMove]->GetType() != FigureType::King)
		{
			moves.push_back({ newX, newY });
		}
	}

	return moves;
}

void Pawn::Draw(sf::RenderWindow& window, float sizeCell, float offsetX, float offsetY) const
{
	float scale = sizeCell / 100.0f;
	_sprite.setScale(scale, scale);
	_sprite.setPosition(_posX * sizeCell + offsetX, _posY * sizeCell + offsetY);

	window.draw(_sprite);
}

std::pair<int, int> Pawn::GetEnPassantGoto(const std::vector<Figure*>& board, int width, int height, const LastMove& lastMove) const
{
	if (GetEnPassantTarget(board, width, height, lastMove) == std::pair<int, int>{ -1, -1 })
		return { -1, -1 };
	return lastMove.to;
}

std::pair<int, int> Pawn::GetEnPassantTarget(const std::vector<Figure*>& board, int width, int height, const LastMove& lastMove) const
{
	if (lastMove.figureType == FigureType::Pawn &&
		std::abs(lastMove.from.second - lastMove.to.second) == 2 &&
		lastMove.to.second == _posY &&
		std::abs(lastMove.to.first - _posX) == 1)
	{
		int offsetX = _posX - lastMove.to.first;
		int offsetY = _team == Team::White ? -1 : 1;

		return { _posX - offsetX, _posY + offsetY };
	}

	return { -1, -1 };
}

void Pawn::SetPosition(int x, int y)
{
	_posX = x;
	_posY = y;
	_isFirstMove = false;
}