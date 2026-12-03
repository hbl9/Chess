#include "Knight.h"
#include <cmath>

Knight::Knight(int posX, int posY, Team team) : Figure(posX, posY, team)
{
	_texture.loadFromFile("assets/Figures.png");
	_sprite.setTexture(_texture);
	if (_team == Team::Black)
		_sprite.setTextureRect(sf::IntRect(350, 115, 100, 100));
	else
		_sprite.setTextureRect(sf::IntRect(350, 0, 100, 100));
	_type = FigureType::Knight;
}

bool Knight::Goto(const std::vector<Figure*>& board, int width, int height, int x, int y)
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

std::vector<std::pair<int, int>> Knight::GetPossibleMoves(const std::vector<Figure*>& board, int width, int height) const
{
	std::vector<std::pair<int, int>> moves;

	for (int y = -2; y <= 2; y++)
		for (int x = -2; x <= 2; x++)
		{
			if (y != 0 && x != 0 && std::abs(std::abs(y) - std::abs(x)) == 1)
			{
				int newX = _posX + x, newY = _posY + y;
				if (newX >= 0 && newX < width && newY >= 0 && newY < height)
				{
					int index = newY * width + newX;
					if (board[index] != nullptr)
					{
						if (board[index]->GetTeam() != _team && board[index]->GetType() != FigureType::King)
							moves.push_back({ newX, newY });
						continue;
					}
					moves.push_back({ newX, newY });
				}
			}
		}

	return moves;
}

void Knight::Draw(sf::RenderWindow& window, float sizeCell, float offsetX, float offsetY) const
{
	float scale = sizeCell / 100.0f;
	_sprite.setScale(scale, scale);
	_sprite.setPosition(_posX * sizeCell + offsetX, _posY * sizeCell + offsetY);

	window.draw(_sprite);
}