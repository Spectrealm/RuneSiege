#include <SFML/Graphics.hpp> // creates window and draws game

//strings for text and vectors
#include <string> 
#include <vector>  

// Name the two players Blue and Red
enum Player { Blue, Red };

// Store rune ID and owner board square
struct Cell
{
	int rune = -1; // rune ID of -1 is an empty square
	Player owner = Blue; // The player who owns the square
};

// name, Sided spike values and if its a Legendary
struct Rune
{
	std::string name; // The rune's name
	int top, right, bottom, left; // The rune's values
	bool legendary; // Whether the rune is legendary
};


// Loads the runes data "Name", "Top, Bottom, Left, Right" Spikes, "Is it a legendary"
const Rune runes[] = {
 { "Egg", 3, 3, 3, 3, false },
 { "Hydra", 1, 5, 1, 1, false },
 { "Dwarf Worker", 2, 4, 5, 3, false },
 { "Dwarf Boss", 5, 2, 1, 2, false },
 { "Crystal Golem", 1, 2, 5, 2, false },
 { "Assassin Master", 2, 2, 2, 5, false },
 { "Old Wizard", 4, 4, 1, 1, false },
 { "Evil Goblin", 1, 4, 4, 1, false },
 { "Guy With Spear", 1, 1, 4, 4, false },
 { "The Glutton", 4, 1, 1, 4, false },
 { "Rat", 4, 2, 4, 2, false },
 { "Hunky Gnome", 2, 4, 2, 4, false },
 { "Hungry Elf", 5, 1, 3, 2, false },
 { "Person", 2, 3, 1, 5, false },
 { "Better Person", 7, 4, 4, 4, false },
 { "Generic Knight", 3, 6, 6, 3, false },
 { "Shield Knight", 5, 2, 5, 7, false },
};
class Game1
{
	// The spacing and size values for placing the squares on the board
	// Size of a square is 112 and each sqaure is placed with a 16 gap from each other
	sf::FloatRect BoardSquare(int row, int col)
	{
		return { 266.f + col * 128.f, 80.f + row * 128.f, 112.f, 112.f };
	}


	std::string Values(const Rune& rune)
	{
		return "Top " + std::to_string(rune.top) +
			" Right " + std::to_string(rune.right) +
			" Bottom " + std::to_string(rune.bottom) +
			" Left " + std::to_string(rune.left);
	}


	sf::RectangleShape HandCard(int index)
	{
		int count = int(hands[turn].size());
		float offset = index - (count - 1) / 2.f;
		sf::RectangleShape card({ 110, 120 });
		card.setOrigin(53, 61);
		card.setPosition(450 + offset * 80, 600);
		card.setFillColor(sf::Color(60, 70, 90));
		card.setOutlineThickness(-2);
		card.setOutlineColor(sf::Color(130, 150, 170));
		if (index == selected)
		{
			card.move(0, -20);
			card.setRotation(0);
			card.setOutlineColor(sf::Color::Yellow);
		}
		return card;
	}

	
public:
	void Run()
	{
		Initialize();
		if (!LoadContent()) return;
		while (window.isOpen())
		{
			Update();
			if (window.isOpen()) Draw();
		}
	}


private:
	// Variables
	int moves = 0;
	std::string message;
	std::vector<int> hands[2]; 	// rune IDs in each player's hand
	Player turn = Blue; // Keeps track of the turns
	int selected = -1;	// the position the player selected & a -1 means no selection.

	Cell board[3][3]; 	// nine squares in a 3X3 Grid
	sf::RenderWindow window;
	sf::Font font;


	// 
	void Initialize()
	{
		window.create(sf::VideoMode(1920, 1080), "Rune Siege",
			sf::Style::Titlebar | sf::Style::Close);
		window.setFramerateLimit(60);
		window.setKeyRepeatEnabled(false);
		StartMatch();
	}


	// Loads content
	bool LoadContent()
	{
		return font.loadFromFile("C:/Windows/Fonts/Gabriola.ttf");
	}


	//Handles Input and soon class updates
	void Update()
	{
		sf::Event event{};
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
		}

		if (event.type == sf::Event::MouseButtonPressed &&
			event.mouseButton.button == sf::Mouse::Left)
		{
			sf::Vector2i pixel(event.mouseButton.x, event.mouseButton.y);
			Click(window.mapPixelToCoords(pixel));
		}

		if (event.type == sf::Event::KeyPressed)
		{
			if (event.key.code == sf::Keyboard::R) StartMatch();
		}
	}


	// Handles the visuals on screen
	void Draw()
	{
		window.clear(sf::Color(20, 28, 38));
		DrawMatch();
		Text("R: quick match", 22, 685, 15);
		window.display();
	}



	void Text(std::string words, float x, float y, int size = 18)
	{
		sf::Text text(words, font, size);
		text.setPosition(x, y);
		window.draw(text);
	}


	//					FUNCTIONS

	void DrawBoard()
	{
		for (int row = 0; row < 3; ++row)
		{
			for (int col = 0; col < 3; ++col)
			{
				sf::FloatRect square = BoardSquare(row, col);
				sf::RectangleShape tile({ square.width, square.height });
				tile.setPosition(square.left, square.top);
				tile.setFillColor(sf::Color(40, 50, 64));
				Cell cell = board[row][col];
				if (cell.rune >= 0)
				{
					sf::Color edge(118, 197, 255);
					tile.setFillColor(sf::Color(40, 85, 134));
					if (cell.owner == Red)
					{
						edge = sf::Color(255, 150, 134);
						tile.setFillColor(sf::Color(129, 57, 57));
					}
					DrawSpikes(square, runes[cell.rune], edge);
				}
				window.draw(tile);
				if (cell.rune >= 0)
					Text(runes[cell.rune].name, square.left + 8, square.top + 46);
			}
		}
	}

	void DrawHandCard(int index)
	{
		sf::RectangleShape card = HandCard(index);
		window.draw(card);
		int id = hands[turn][index];
		sf::Text name(runes[id].name, font, 15);
		name.setPosition(card.getTransform().transformPoint(7, 8));
		name.setRotation(card.getRotation());
		window.draw(name);
	}


	void DrawHand()
	{
		for (int i = 0; i < int(hands[turn].size()); ++i)
		{
			if (i != selected) DrawHandCard(i);
		}
		if (selected >= 0)
		{
			DrawHandCard(selected);
			int id = hands[turn][selected];
			Text(Values(runes[id]), 270, 490);
		}
	}

	void DrawEdge(int count, float x, float y, int angle, sf::Color color)
	{
		sf::ConvexShape tooth(3);
		tooth.setPoint(0, { -6.5f, 0 });
		tooth.setPoint(1, { 0, -12 });
		tooth.setPoint(2, { 6.5f, 0 });
		tooth.setRotation(float(angle));
		tooth.setFillColor(color);
		int firstSlot = (7 - count) / 2;
		for (int i = 0; i < count; ++i)
		{
			float offset = (firstSlot + i) * 14.f;
			if (angle == 0 || angle == 180)
				tooth.setPosition(x + offset, y);
			else
				tooth.setPosition(x, y + offset);
			window.draw(tooth);
		}
	}


	void DrawSpikes(sf::FloatRect square, const Rune& rune, sf::Color color)
	{
		float x = square.left;
		float y = square.top;
		DrawEdge(rune.top, x + 10, y, 0, color);
		DrawEdge(rune.right, x + square.width, y + 17, 90, color);
		DrawEdge(rune.bottom, x + 17, y + square.height, 180, color);
		DrawEdge(rune.left, x, y + 10, 270, color);
	}

	void Capture(int row, int column)
	{
		const Rune& played = runes[board[row][column].rune];
		if (row > 0)
		{
			Cell& above = board[row - 1][column];
			if (above.rune >= 0 && played.top > runes[above.rune].bottom)
				above.owner = turn;
		}
		if (column < 2)
		{
			Cell& right = board[row][column + 1];
			if (right.rune >= 0 && played.right > runes[right.rune].left)
				right.owner = turn;
		}
		if (row < 2)
		{
			Cell& below = board[row + 1][column];
			if (below.rune >= 0 && played.bottom > runes[below.rune].top)
				below.owner = turn;
		}
		if (column > 0)
		{
			Cell& left = board[row][column - 1];
			if (left.rune >= 0 && played.left > runes[left.rune].right)
				left.owner = turn;
		}
	}



	bool HandCardContains(int index, sf::Vector2f mouse)
	{
		sf::RectangleShape card = HandCard(index);
		sf::Vector2f local = card.getInverseTransform().transformPoint(mouse);
		return card.getLocalBounds().contains(local);
	}


	int CardAt(sf::Vector2f mouse)
	{
		// Check the lifted card first. It sits on top of the others.
		if (selected >= 0 && HandCardContains(selected, mouse))
			return selected;
		for (int i = int(hands[turn].size()) - 1; i >= 0; --i)
		{
			if (HandCardContains(i, mouse)) return i;
		}
		return -1;
	}


	void Click(sf::Vector2f mouse)
	{
		if (moves == 9) return;
		int card = CardAt(mouse);
		if (card >= 0)
		{
			selected = card;
			return;
		}
		for (int row = 0; row < 3; ++row)
		{
			for (int col = 0; col < 3; ++col)
			{
				if (BoardSquare(row, col).contains(mouse))
				{
					Place(row, col);
					return;
				}
			}
		}
	}

	void ClearBoard()
	{
		for (int row = 0; row < 3; ++row)
		{
			for (int column = 0; column < 3; ++column)
				board[row][column] = Cell{};
		}
		turn = Blue;
		selected = -1;
		moves = 0;
	}
	void StartMatch()
	{
		ClearBoard();
		hands[Blue] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };
		hands[Red] = { 13, 12, 11, 10, 9, 8, 7, 6, 5 };
		message = "Choose a card, then an empty square.";
	}

	void DrawMatch()
	{
		std::string score = "Blue " + std::to_string(Score(Blue));
		score += " Red " + std::to_string(Score(Red));
		Text(score, 266, 20, 24);
		DrawBoard();
		Text(message, 28, 455);
		if (moves < 9)
		{
			if (turn == Blue) Text("Blue's hand", 28, 500);
			else Text("Red's hand", 28, 500);
			DrawHand();
		}
	}

	void SwitchTurn()
	{
		if (turn == Blue)
			turn = Red;
		else
			turn = Blue;
	}

	int Score(Player team)
	{
		int score = 0;
		for (int row = 0; row < 3; ++row)
		{
			for (int column = 0; column < 3; ++column)
			{
				const Cell& cell = board[row][column];
				if (cell.rune != -1 && cell.owner == team)
					++score;
			}
		}
		return score;
	}
	void Place(int row, int column)
	{
		if (selected < 0 || moves == 9) return;
		if (board[row][column].rune >= 0) return;
		std::vector<int>& hand = hands[turn];
		board[row][column] = { hand[selected], turn };
		hand.erase(hand.begin() + selected);
		selected = -1;
		++moves;
		Capture(row, column);
		SwitchTurn();
		if (moves == 9)
		{
			message = "Draw";
			if (Score(Blue) > Score(Red)) message = "Blue wins";
			if (Score(Red) > Score(Blue)) message = "Red wins";
		}
	}



};

// Starts the game
int main()
{
	Game1 game;
	game.Run();
}
