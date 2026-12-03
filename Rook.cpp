#include "Rook.h"

Rook::Rook(int posX, int posY, Team team) : Figure(posX, posY, team)
{
	_texture.loadFromFile("assets/Figures.png");
	_sprite.setTexture(_texture);
	if (_team == Team::Black)
		_sprite.setTextureRect(sf::IntRect(470, 115, 100, 100));
	else
		_sprite.setTextureRect(sf::IntRect(470, 0, 100, 100));
	_type = FigureType::Rook;
}

bool Rook::Goto(const std::vector<Figure*>& board, int width, int height, int x, int y)
{
	std::vector<std::pair<int, int>> moves = GetPossibleMoves(board, width, height);

	for (const std::pair<int, int>& move : moves)
	{
		if (move.first == x && move.second == y)
		{
			_posX = x;
			_posY = y;

			return true;
		}
	}

	return false;
}

std::vector<std::pair<int, int>> Rook::GetPossibleMoves(const std::vector<Figure*>& board, int width, int height) const
{
	std::vector<std::pair<int, int>> moves;

	for (int y = _posY + 1; y < height; y++) // y++
	{
		int index = y * width + _posX;
		if (board[index] != nullptr)
		{
			if (board[index]->GetTeam() != _team && board[index]->GetType() != FigureType::King)
				moves.push_back({ _posX, y });
			break;
		}
		moves.push_back({ _posX, y });
	}
	for (int y = _posY - 1; y >= 0; y--) // y--
	{
		int index = y * width + _posX;
		if (board[index] != nullptr)
		{
			if (board[index]->GetTeam() != _team && board[index]->GetType() != FigureType::King)
				moves.push_back({ _posX, y });
			break;
		}
		moves.push_back({ _posX, y });
	}
	for (int x = _posX + 1; x < width; x++) // x++
	{
		int index = _posY * width + x;
		if (board[index] != nullptr)
		{
			if (board[index]->GetTeam() != _team && board[index]->GetType() != FigureType::King)
				moves.push_back({ x, _posY });
			break;
		}
		moves.push_back({ x, _posY });
	}
	for (int x = _posX - 1; x >= 0; x--) // x--
	{
		int index = _posY * width + x;
		if (board[index] != nullptr)
		{
			if (board[index]->GetTeam() != _team && board[index]->GetType() != FigureType::King)
				moves.push_back({ x, _posY });
			break;
		}
		moves.push_back({ x, _posY });
	}

	return moves;
}

void Rook::Draw(sf::RenderWindow& window, float sizeCell, float offsetX, float offsetY) const
{
	float scale = sizeCell / 100.0f;
	_sprite.setScale(scale, scale);
	_sprite.setPosition(_posX * sizeCell + offsetX, _posY * sizeCell + offsetY);

	window.draw(_sprite);
}