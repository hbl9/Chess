#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

class Figure;

class Board
{
public:
	~Board();

	void InitChess();

	void HandleEvent(sf::Event& event, sf::RenderWindow& window);

	void WindowResize(int width, int height);

	void Draw(sf::RenderWindow& window) const;

private:
	std::vector<Figure*> _board;
	Figure* _selectedFigure = nullptr;
	sf::Color _lightColor{ 240, 217, 181 }, _darkColor{ 181, 136, 99 };
	int _widthCountCells, _heightCountCells;
	int _selectedX = -1, _selectedY = -1;
	int _offsetCell;
	float _offsetX, _offsetY;
	float _sizeScale = 0.8f, _sizeBoard, _sizeCell;
};