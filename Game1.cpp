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
		hands[Blue] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };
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
	}


	// Handles the visuals on screen
	void Draw()
	{
		window.clear(sf::Color(20, 30, 40));
		Text("Rune Siege", 30, 20, 40);		
		DrawBoard();
		DrawHand();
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
					tile.setFillColor(sf::Color(40, 90, 130));
					if (cell.owner == Red)
						tile.setFillColor(sf::Color(130, 60, 60));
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
		int card = CardAt(mouse);
		if (card >= 0)
		{
			selected = card;
			return;
		}
	}
};

// Starts the game
int main()
{
	Game1 game;
	game.Run();
}
