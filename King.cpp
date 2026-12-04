#include "King.h"

King::King(int posX, int posY, Team team) : Figure(posX, posY, team)
{
	_texture.loadFromFile("assets/Figures.png");
	_sprite.setTexture(_texture);
	if (_team == Team::Black)
		_sprite.setTextureRect(sf::IntRect(-5, 115, 100, 100));
	else
		_sprite.setTextureRect(sf::IntRect(-5, 0, 100, 100));
	_type = FigureType::King;
}

bool King::Goto(const std::vector<Figure*>& board, int width, int height, int x, int y)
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

std::vector<std::pair<int, int>> King::GetPossibleMoves(const std::vector<Figure*>& board, int width, int height) const
{
	std::vector<std::pair<int, int>> moves;

	for (int y = -1; y <= 1; y++)
		for (int x = -1; x <= 1; x++)
		{
			int newY = _posY + y, newX = _posX + x;
			int index = newY * width + newX;
			if (newY >= 0 && newY < height && newX >= 0 && newX < width)
			{
				if (board[index] != nullptr)
				{
					if (board[index]->GetTeam() != _team && board[index]->GetType() != FigureType::King)
						moves.push_back({ newX, newY });
					continue;
				}
				moves.push_back({ newX, newY });
			}
		}

	return moves;
}

void King::Draw(sf::RenderWindow& window, float sizeCell, float offsetX, float offsetY) const
{
	float scale = sizeCell / 100.0f;
	_sprite.setScale(scale, scale);
	_sprite.setPosition(_posX * sizeCell + offsetX, _posY * sizeCell + offsetY);

	window.draw(_sprite);
}