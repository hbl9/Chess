#include "Pawn.h"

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
	// TODO: Добавить проходную пешку.
	if (_team == Team::White)
	{
		if (_isFirstMove)
		{
			if (board[(_posY - 2) * width + _posX] == nullptr && board[(_posY - 1) * width + _posX] == nullptr)
				moves.push_back({ _posX, _posY - 2 });
		}
		if (board[(_posY - 1) * width + _posX] == nullptr)
			moves.push_back({ _posX, _posY - 1 });

		int possibleMove = (_posY - 1) * width + _posX;
		if (board[possibleMove + 1] != nullptr && board[possibleMove + 1]->GetTeam() != _team)
			moves.push_back({ _posX + 1, _posY - 1 });
		if (board[possibleMove - 1] != nullptr && board[possibleMove - 1]->GetTeam() != _team)
			moves.push_back({ _posX - 1, _posY - 1 });
	}
	else if (_team == Team::Black)
	{
		if (_isFirstMove)
		{
			if (board[(_posY + 2) * width + _posX] == nullptr && board[(_posY + 1) * width + _posX] == nullptr)
				moves.push_back({ _posX, _posY + 2 });
		}
		if (board[(_posY + 1) * width + _posX] == nullptr)
			moves.push_back({ _posX, _posY + 1 });

		int possibleMove = (_posY + 1) * width + _posX;
		if (board[possibleMove + 1] != nullptr && board[possibleMove + 1]->GetTeam() != _team)
			moves.push_back({ _posX + 1, _posY + 1 });
		if (board[possibleMove - 1] != nullptr && board[possibleMove - 1]->GetTeam() != _team)
			moves.push_back({ _posX - 1, _posY + 1 });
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