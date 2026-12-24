#include <iostream>
#include <conio.h> //_kbhit(), _getch()
#include <cstdlib>
#include <ctime>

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

	//플레이어
	int PlayerX = 1;
	int PlayerY = 1;
	char PlayerShape = 'P';

	//몬스터
	int MonsterX = 8;
	int MonsterY = 8;
	char MonsterShape = 'M';

	srand(static_cast<unsigned int>(time(nullptr))); // 실행마다 시드 변경



	while (bRunning)
	{
		//Input
		int Key = 0;

		//if (_kbhit())
		//{
		//
		//}

		Key = _getch();
		Key = toupper(Key);

		//Tick
		if (Key == 'W')
		{
			if (Map[PlayerY - 1][PlayerX] != 1)
			{
				PlayerY -= 1;
			}
		}
		else if (Key == 'A')
		{
			if (Map[PlayerY][PlayerX - 1] != 1)
			{
				PlayerX -= 1;
			}
		}
		else if (Key == 'S')
		{
			if (Map[PlayerY + 1][PlayerX] != 1)
			{
				PlayerY += 1;
			}
		}
		else if (Key == 'D')
		{
			if (Map[PlayerY][PlayerX + 1] != 1)
			{
				PlayerX += 1;
			}
		}
		else if (Key == 27) // esc
		{
			bRunning = false;
		}
		else
		{

		}

		// 몬스터 랜덤 이동
		int MonsterMove = rand() % 4 + 1; // 1~4
		switch (MonsterMove)
		{
		case 1:
		{
			if (Map[MonsterY][MonsterX - 1] != 1)
			{
				MonsterX -= 1; // 
				break;
			}
		}
		case 2:
		{
			if (Map[MonsterY][MonsterX + 1] != 1)
			{
				MonsterX += 1; // 
				break;
			}
		}
		case 3:
		{
			if (Map[MonsterY - 1][MonsterX] != 1)
			{
				MonsterY -= 1; // 
				break;
			}
		}
		case 4:
		{
			if (Map[MonsterY + 1][MonsterX] != 1)
			{
				MonsterY += 1; // 
				break;
			}
		}
		default:
			break;
		}

		//Render
		system("cls");

		for (int Y = 0; Y < MAX_Y_SIZE; ++Y)
		{
			for (int X = 0; X < MAX_X_SIZE; ++X)
			{
				if (PlayerX == X && PlayerY == Y)
				{
					cout << PlayerShape << " ";
				}
				else if (MonsterX == X && MonsterY == Y)
				{
					cout << MonsterShape << " ";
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