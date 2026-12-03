#pragma once

#include "Figure.h"

class Pawn : public Figure
{
public:
	Pawn(int posX, int posY, Team team);

	bool Goto(const std::vector<Figure*>& board, int width, int height, int x, int y) override;

	std::vector<std::pair<int, int>> GetPossibleMoves(const std::vector<Figure*>& board, int width, int height) const override;

	void Draw(sf::RenderWindow& window, float cellSize, float offsetX, float offsetY) const override;

private:
	sf::Texture _texture;
	mutable sf::Sprite _sprite;
	bool _isFirstMove = true;
};