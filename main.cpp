#include <iostream>
#include <conio.h>


using namespace std;

#define MAX_Y_SIZE 10
#define MAX_X_SIZE 10

int main()
{
	int Map[MAX_Y_SIZE][MAX_X_SIZE] =
	{
		{1,1,1,1,1,1,1,1,1,1},
		{1,0,0,0,0,0,0,0,0,1},
		{1,0,1,0,0,0,1,0,0,1},
		{1,0,0,0,0,0,0,0,0,1},
		{1,0,0,0,1,0,0,0,0,1},
		{1,0,0,0,1,0,0,0,0,1},
		{1,0,0,0,1,0,0,0,0,1},
		{1,0,0,0,0,0,1,0,0,1},
		{1,0,0,1,0,0,0,0,0,1},
		{1,1,1,1,1,1,1,1,1,1},

	};

	char MapData[10] = { ' ', '#', };

	bool bRunning = true;

	int PlayerX = 1;
	int PlayerY = 1;


	while (bRunning)
	{
		//Input
		int Key = 0;
		Key = _getch();


		//Tick
		if (Key == 'w' || Key == 'W')
		{
			if (Map[PlayerY - 1][PlayerX] != 1)
			{
				PlayerY -= 1;
			}
		}
		else if (Key == 'a' || Key == 'A')
		{
			if (Map[PlayerY][PlayerX - 1] != 1)
			{
				PlayerX -= 1;
			}
		}
		else if (Key == 's' || Key == 'S')
		{
			if (Map[PlayerY + 1][PlayerX] != 1)
			{
				PlayerY += 1;
			}
		}
		else if (Key == 'd' || Key == 'D')
		{
			if (Map[PlayerY][PlayerX + 1] != 1)
			{
				PlayerX += 1;
			}
		}
		else
		{

		}


		//Render
		system("cls");
		for (int Y = 0; Y < MAX_Y_SIZE; ++Y)
		{
			for (int X = 0; X < MAX_X_SIZE; ++X)
			{
				if (PlayerX == X && PlayerY == Y)
				{
					cout << "P" << " ";
				}
				else {
					cout << MapData[Map[Y][X]] << " ";

				}

			}
			cout << endl;
		}
		cout << endl;
	}

	return 0;
}