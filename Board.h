#pragma once

#include "Figure.h"
#include <SFML/Graphics.hpp>
#include <vector>

struct LastMove
{
	std::pair<int, int> from = { -1, -1 }, to = { -1, -1 };
	FigureType figureType = FigureType::Queen;
};

class Board
{
public:
	~Board();

	void InitChess();

	void HandleEvent(sf::Event& event, sf::RenderWindow& window);

	void WindowResize(int width, int height);

	void Draw(sf::RenderWindow& window) const;
	void DrawChoice(sf::RenderWindow& window, int x, int y) const;  // X и Y - для какой клетки рисовать окно выбора

private:
	struct ChoicePanel { float x, y, step; };

	ChoicePanel GetChoicePanel() const;

	std::vector<Figure*> _board;
	Figure* _selectedFigure = nullptr;
	LastMove _lastMove;
	sf::Texture _texture;
	int _widthCountCells, _heightCountCells;
	int _selectedX = -1, _selectedY = -1;
	int _choiceX = -1, _choiceY = -1, _selectedChoice = -1;
	int _offsetCell;
	float _offsetX, _offsetY;
	float _sizeScale = 0.8f, _sizeBoard, _sizeCell;
	bool _showChoice = false;
};