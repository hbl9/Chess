#include "Queen.h"

Queen::Queen(int posX, int posY, Team team) : Figure(posX, posY, team)
{
	_texture.loadFromFile("assets/Figures.png");
	_sprite.setTexture(_texture);
	if (_team == Team::Black)
		_sprite.setTextureRect(sf::IntRect(115, 115, 100, 100));
	else
		_sprite.setTextureRect(sf::IntRect(115, 0, 100, 100));
	_type = FigureType::Queen;
}

bool Queen::Goto(const std::vector<Figure*>& board, int width, int height, int x, int y)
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

std::vector<std::pair<int, int>> Queen::GetPossibleMoves(const std::vector<Figure*>& board, int width, int height) const
{
	std::vector<std::pair<int, int>> moves;

	int y = _posY + 1, x = _posX + 1;  // y++ x++
	while (y < height && x < width)
	{
		if (board[y * width + x] != nullptr)
		{
			if (board[y * width + x]->GetTeam() != _team && board[y * width + x]->GetType() != FigureType::King)
				moves.push_back({ x, y });
			break;
		}
		moves.push_back({ x, y });

		y++; x++;
	}

	y = _posY + 1, x = _posX - 1;  // y++ x--
	while (y < height && x >= 0)
	{
		if (board[y * width + x] != nullptr)
		{
			if (board[y * width + x]->GetTeam() != _team && board[y * width + x]->GetType() != FigureType::King)
				moves.push_back({ x, y });
			break;
		}
		moves.push_back({ x, y });

		y++; x--;
	}

	y = _posY - 1, x = _posX - 1;  // y-- x--
	while (y >= 0 && x >= 0)
	{
		if (board[y * width + x] != nullptr)
		{
			if (board[y * width + x]->GetTeam() != _team && board[y * width + x]->GetType() != FigureType::King)
				moves.push_back({ x, y });
			break;
		}
		moves.push_back({ x, y });

		y--; x--;
	}

	y = _posY - 1, x = _posX + 1;  // y-- x++
	while (y >= 0 && x < width)
	{
		if (board[y * width + x] != nullptr)
		{
			if (board[y * width + x]->GetTeam() != _team && board[y * width + x]->GetType() != FigureType::King)
				moves.push_back({ x, y });
			break;
		}
		moves.push_back({ x, y });

		y--; x++;
	}

	for (int y = _posY + 1; y < height; y++) // y++
	{
		if (board[y * width + _posX] != nullptr)
		{
			if (board[y * width + _posX]->GetTeam() != _team && board[y * width + _posX]->GetType() != FigureType::King)
				moves.push_back({ _posX, y });
			break;
		}
		moves.push_back({ _posX, y });
	}
	for (int y = _posY - 1; y >= 0; y--) // y--
	{
		if (board[y * width + _posX] != nullptr)
		{
			if (board[y * width + _posX]->GetTeam() != _team && board[y * width + _posX]->GetType() != FigureType::King)
				moves.push_back({ _posX, y });
			break;
		}
		moves.push_back({ _posX, y });
	}
	for (int x = _posX + 1; x < width; x++) // x++
	{
		if (board[_posY * width + x] != nullptr)
		{
			if (board[_posY * width + x]->GetTeam() != _team && board[_posY * width + x]->GetType() != FigureType::King)
				moves.push_back({ x, _posY });
			break;
		}
		moves.push_back({ x, _posY });
	}
	for (int x = _posX - 1; x >= 0; x--) // x--
	{
		if (board[_posY * width + x] != nullptr)
		{
			if (board[_posY * width + x]->GetTeam() != _team && board[_posY * width + x]->GetType() != FigureType::King)
				moves.push_back({ x, _posY });
			break;
		}
		moves.push_back({ x, _posY });
	}

	return moves;
}

void Queen::Draw(sf::RenderWindow& window, float sizeCell, float offsetX, float offsetY) const
{
	float scale = sizeCell / 100.0f;
	_sprite.setScale(scale, scale);
	_sprite.setPosition(_posX * sizeCell + offsetX, _posY * sizeCell + offsetY);

	window.draw(_sprite);
}