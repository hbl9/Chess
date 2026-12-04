#pragma once

#include "Figure.h"
#include "Board.h"

class Pawn : public Figure
{
public:
	Pawn(int posX, int posY, Team team);

	bool Goto(const std::vector<Figure*>& board, int width, int height, int x, int y) override;

	std::vector<std::pair<int, int>> GetPossibleMoves(const std::vector<Figure*>& board, int width, int height) const override;

	void Draw(sf::RenderWindow& window, float cellSize, float offsetX, float offsetY) const override;

	std::pair<int, int> GetEnPassantGoto(const std::vector<Figure*>& board, int width, int height, const LastMove& lastMove) const;	   // Для хода
	std::pair<int, int> GetEnPassantTarget(const std::vector<Figure*>& board, int width, int height, const LastMove& lastMove) const;  // Для подсветки

	void SetPosition(int x, int y);  // Для хода проходной пешки

private:
	sf::Texture _texture;
	mutable sf::Sprite _sprite;
	bool _isFirstMove = true;
};