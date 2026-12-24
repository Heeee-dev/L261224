#include <iostream>	//cout
#include <conio.h>	//_kbhit, _getch
#include <cstdlib>	//srand
#include <ctime>	//time

using namespace std;

#define MAX_Y_SIZE 10
#define MAX_X_SIZE 10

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

int Key = 0;

int Running = 0;

struct FVector2D
{
	int X;
	int Y;
};

typedef struct _CharactorInfo
{
	FVector2D Location;
	char Shape;
	int Attack;
	int HP;

} FCharactorInfo;

FCharactorInfo PlayerInfo = { 1, 1, 'P', 30, 100 };
FCharactorInfo MonsterInfo{ 8,8,'M', 30, 100 };

//플레이어

//몬스터

int MonsterExcuteMoveTick = 10;
int MonsterTickCount = 1;

void Input();
void Tick();
void Render();
int Battle();

int main()
{
	srand(static_cast<unsigned int>(time(nullptr))); // 실행마다 시드 변경

	while (Running == 0)
	{
		Input();
		Tick();
		Render();

	}


	return 0;
}

void Input()
{
	//Input
	if (_kbhit())
	{
		Key = _getch();
		Key = toupper(Key);

	}

}

void Tick()
{


	if (Key == 'W')
	{
		if (Map[PlayerInfo.Location.Y - 1][PlayerInfo.Location.X] != 1)
		{
			PlayerInfo.Location.Y -= 1;
		}
	}
	else if (Key == 'A')
	{
		if (Map[PlayerInfo.Location.Y][PlayerInfo.Location.X - 1] != 1)
		{
			PlayerInfo.Location.X -= 1;
		}
	}
	else if (Key == 'S')
	{
		if (Map[PlayerInfo.Location.Y + 1][PlayerInfo.Location.X] != 1)
		{
			PlayerInfo.Location.Y += 1;
		}
	}
	else if (Key == 'D')
	{
		if (Map[PlayerInfo.Location.Y][PlayerInfo.Location.X + 1] != 1)
		{
			PlayerInfo.Location.X += 1;
		}
	}
	else if (Key == 27) // esc
	{
		Running = 9;
	}
	else
	{

	}
	if ((MonsterInfo.Location.X == PlayerInfo.Location.X) && (MonsterInfo.Location.Y == PlayerInfo.Location.Y))
	{
		Running = Battle();
		if (Running == 1)
		{
			cout << "플레이어가 승리했습니다." << endl;
		}
		if (Running == 2)
		{
			cout << "플레이어가 패배했습니다." << endl;
		}
		if (Running == 3)
		{
			cout << "무승부 입니다." << endl;
		}
	}

	if (MonsterTickCount % MonsterExcuteMoveTick == 0)
	{
		MonsterTickCount = 0;
		//몬스터 랜덤 이동
		int MonsterMove = rand() % 4 + 1; // 1~4
		switch (MonsterMove)
		{
		case 1:
		{
			if (Map[MonsterInfo.Location.Y][MonsterInfo.Location.X - 1] != 1)
			{
				MonsterInfo.Location.X -= 1;
				break;
			}
		}
		case 2:
		{
			if (Map[MonsterInfo.Location.Y][MonsterInfo.Location.X + 1] != 1)
			{
				MonsterInfo.Location.X += 1;
				break;
			}
		}
		case 3:
		{
			if (Map[MonsterInfo.Location.Y - 1][MonsterInfo.Location.X] != 1)
			{
				MonsterInfo.Location.Y -= 1;
				break;
			}
		}
		case 4:
		{
			if (Map[MonsterInfo.Location.Y + 1][MonsterInfo.Location.X] != 1)
			{
				MonsterInfo.Location.Y += 1;
				break;
			}
		}
		default:
			break;
		}
	}
	MonsterTickCount++;
	Key = 0;
}

void Render()
{
	if (Running == 0)
	{
		system("cls");

		for (int Y = 0; Y < MAX_Y_SIZE; ++Y)
		{
			for (int X = 0; X < MAX_X_SIZE; ++X)
			{
				if (PlayerInfo.Location.X == X && PlayerInfo.Location.Y == Y)
				{
					cout << PlayerInfo.Shape << " ";
				}
				else if (MonsterInfo.Location.X == X && MonsterInfo.Location.Y == Y)
				{
					cout << MonsterInfo.Shape << " ";
				}
				else {
					cout << MapData[Map[Y][X]] << " ";

				}

			}
			cout << endl;
		}
		cout << endl;
	}
}

int Battle()
{
	while (PlayerInfo.HP > 0 && MonsterInfo.HP > 0)
	{
		cout << "Player HP는 " << PlayerInfo.HP << "입니다" << endl;
		cout << "Monster HP는 " << MonsterInfo.HP << "입니다" << endl;

		//GameLoop
		for (; PlayerInfo.HP > 0 && MonsterInfo.HP > 0;) //Frame
		{

			//Render

			cout << "1 : 공격, 2 : 방어 ?" << endl;

			//Input
			Key = _getch();


			if (Key == '1') {

				cout << "------------------------공격------------------------" << endl;

				float PlayerPercent = (float)(rand() % 100 + 1) / 100;
				float MonsterPercent = (float)(rand() % 100 + 1) / 100;

				int AttackDamage[2] = { 0 };
				AttackDamage[0] = (int)(PlayerInfo.Attack * PlayerPercent);
				AttackDamage[1] = (int)(MonsterInfo.Attack * MonsterPercent);

				MonsterInfo.HP -= (int)(PlayerInfo.Attack * PlayerPercent);
				PlayerInfo.HP -= (int)(MonsterInfo.Attack * MonsterPercent);
				cout << "플레이어가 " << AttackDamage[0] << " 공격했습니다" << endl;
				cout << "몬스터가 " << AttackDamage[1] << " 공격했습니다" << endl;

			}
			if (Key == '2') {

				cout << "------------------------방어------------------------" << endl;

				int DefenseDamage[2] = { 0 };

				float PlayerPercent = (float)(rand() % 100 + 1) / 100;
				float MonsterPercent = (float)(rand() % 100 + 1) / 100;

				int AttackDamage[2] = { 0 };
				AttackDamage[0] = (int)(PlayerInfo.Attack * PlayerPercent);
				AttackDamage[1] = (int)(MonsterInfo.Attack * MonsterPercent);

				DefenseDamage[0] = (int)(MonsterInfo.Attack * MonsterPercent) * 0.3;
				DefenseDamage[1] = (int)(PlayerInfo.Attack * PlayerPercent) * 0.3;

				MonsterInfo.HP -= (int)(PlayerInfo.Attack * PlayerPercent) * 0.7;
				PlayerInfo.HP -= (int)(MonsterInfo.Attack * MonsterPercent) * 0.7;


				cout << "플레이어가 " << AttackDamage[0] << " 공격했습니다" << endl;
				cout << "몬스터가 " << DefenseDamage[1] << " 만큼 피해를 덜 입었습니다" << endl;
				cout << endl;
				cout << "몬스터가 " << AttackDamage[1] << " 공격했습니다" << endl;
				cout << "플레이어가 " << DefenseDamage[0] << " 방어했습니다" << endl;


			}
			cout << endl;

			PlayerInfo.HP = PlayerInfo.HP < 0 ? 0 : PlayerInfo.HP;
			MonsterInfo.HP = MonsterInfo.HP < 0 ? 0 : MonsterInfo.HP;

			cout << "Player HP는 " << PlayerInfo.HP << "입니다" << endl;
			cout << "Monster HP는 " << MonsterInfo.HP << "입니다" << endl;
			cout << "-----------------------------------------------" << endl;

		}

		cout << "Player HP는 " << PlayerInfo.HP << "입니다" << endl;
		cout << "Monster HP는 " << MonsterInfo.HP << "입니다" << endl;
		cout << endl;

		if (PlayerInfo.HP == 0 && MonsterInfo.HP != 0)
		{
			cout << "몬스터가 이겼습니다!" << endl;
			return 2;
		}
		else if (MonsterInfo.HP == 0 && PlayerInfo.HP != 0)
		{
			cout << "플레이어가 이겼습니다!" << endl;
			return 1;
		}
		else
		{
			cout << "둘 다 졌습니다" << endl;
			return 3;
		}
		Key = 0;
	}
}
