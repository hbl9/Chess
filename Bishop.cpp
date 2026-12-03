#include "Bishop.h"

Bishop::Bishop(int posX, int posY, Team team) : Figure(posX, posY, team)
{
	_texture.loadFromFile("assets/Figures.png");
	_sprite.setTexture(_texture);
	if (_team == Team::Black)
		_sprite.setTextureRect(sf::IntRect(233, 115, 100, 100));
	else
		_sprite.setTextureRect(sf::IntRect(233, 0, 100, 100));
	_type = FigureType::Bishop;
}

bool Bishop::Goto(const std::vector<Figure*>& board, int width, int height, int x, int y)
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

std::vector<std::pair<int, int>> Bishop::GetPossibleMoves(const std::vector<Figure*>& board, int width, int height) const
{
	std::vector<std::pair<int, int>> moves;

	int y = _posY + 1, x = _posX + 1;  // y++ x++
	while (y < height && x < width)
	{
		int index = y * width + x;
		if (board[index] != nullptr)
		{
			if (board[index]->GetTeam() != _team && board[index]->GetType() != FigureType::King)
				moves.push_back({ x, y });
			break;
		}
		moves.push_back({ x, y });

		y++; x++;
	}

	y = _posY + 1, x = _posX - 1;  // y++ x--
	while (y < height && x >= 0)
	{
		int index = y * width + x;
		if (board[index] != nullptr)
		{
			if (board[index]->GetTeam() != _team && board[index]->GetType() != FigureType::King)
				moves.push_back({ x, y });
			break;
		}
		moves.push_back({ x, y });

		y++; x--;
	}

	y = _posY - 1, x = _posX - 1;  // y-- x--
	while (y >= 0 && x >= 0)
	{
		int index = y * width + x;
		if (board[index] != nullptr)
		{
			if (board[index]->GetTeam() != _team && board[index]->GetType() != FigureType::King)
				moves.push_back({ x, y });
			break;
		}
		moves.push_back({ x, y });

		y--; x--;
	}

	y = _posY - 1, x = _posX + 1;  // y-- x++
	while (y >= 0 && x < width)
	{
		int index = y * width + x;
		if (board[index] != nullptr)
		{
			if (board[index]->GetTeam() != _team && board[index]->GetType() != FigureType::King)
				moves.push_back({ x, y });
			break;
		}
		moves.push_back({ x, y });

		y--; x++;
	}

	return moves;
}

void Bishop::Draw(sf::RenderWindow& window, float sizeCell, float offsetX, float offsetY) const
{
	float scale = sizeCell / 100.0f;
	_sprite.setScale(scale, scale);
	_sprite.setPosition(_posX * sizeCell + offsetX, _posY * sizeCell + offsetY);

	window.draw(_sprite);
}