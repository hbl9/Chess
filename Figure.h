#pragma once

#include <SFML/Graphics.hpp>

enum class Team { White, Black };

enum class FigureType
{
	Rook, Knight, Bishop,
	Queen, King, Pawn
};

class Figure
{
public:
	~Figure() = default;

	std::pair<int, int> GetPosition() const { return { _posX, _posY }; }
	FigureType GetType() const { return _type; }
	Team GetTeam() const { return _team; }

	virtual bool Goto(const std::vector<Figure*>& board, int width, int height, int x, int y) = 0;

	virtual std::vector<std::pair<int, int>> GetPossibleMoves(const std::vector<Figure*>& board, int width, int height) const = 0;

	virtual void Draw(sf::RenderWindow& window, float sizeCell, float offsetX, float offsetY) const = 0;

protected:
	Figure(int posX, int posY, Team team) : _posX(posX < 0 ? 0 : posX), _posY(posY < 0 ? 0 : posY), _team(team) {}

	Team _team;
	FigureType _type;
	int _posX, _posY;  // Отчёт позиции с левого верхнего угла
};