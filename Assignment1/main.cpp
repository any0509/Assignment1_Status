#include <iostream>
#include <random>
using namespace std;

int LV = 1, HP, MP, AP, DP, SAN;

void addPotion(int* p_HPPotion, int* p_MPPotion) {
	++(*p_HPPotion);
	++(*p_MPPotion);
}

void setPotion(int count, int* p_HPPotion, int* p_MPPotion) {

	switch (count) {
	case 1:
		if (*p_MPPotion != 0) {
			*p_MPPotion -= 1;
			MP += 20;
			cout << "* MP가 20 증가되었습니다. 포션이 1개 차감됩니다." << endl;
			cout << "남은 포션 수: " << *p_MPPotion << endl;
		}
		else {
			cout << "포션이 부족합니다." << endl;
		}

		break;
	case 2:
		if (*p_HPPotion != 0) {
			*p_HPPotion -= 1;
			HP += 20;
			cout << "* HP가 20 증가되었습니다. 포션이 1개 차감됩니다." << endl;
			cout << "남은 포션 수: " << *p_HPPotion << endl;
		}
		else {
			cout << "포션이 부족합니다." << endl;
		}


		break;
	case 3:	// 공격력 2배
		AP *= 2;
		cout << "* 공격력이 2배로 증가되었습니다." << endl;
		break;
	case 4:	// 방어력 2배
		DP *= 2;
		cout << "* 방어력이 2배로 증가되었습니다." << endl;
		break;
	case 5:	// 능력치 출력
		cout << "LV: " << LV << endl;
		cout << "HP: " << HP << endl;
		cout << "MP: " << MP << endl;
		cout << "공격력: " << AP << endl;
		cout << "방어력: " << DP << endl;
		cout << "이성: " << SAN << endl;
		cout << "HP 포션: " << *p_HPPotion << endl;
		cout << "MP 포션: " << *p_MPPotion << endl;

		break;
	case 6:
		++LV;
		addPotion(p_HPPotion, p_MPPotion);
		cout << "* 레벨업! HP/MP 포션이 지급됩니다." << endl;
		cout << "남은 HP/MP 포션 수 : " << *p_HPPotion << "/" << *p_MPPotion << endl;
		break;
	default:
		break;
	}
}

int roll1d6() {
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<int> dis(1, 6);

	return dis(gen);
}

// 이성치 초기화값 계산
void setSAN() {
	int result = 0;
	for (int i = 0; i < 3; ++i) {
		result += roll1d6();
	}
	SAN = result * 5;
}





int main() {
	int status[4] = { 0 };
	int HPPotion, MPPotion;

	cout << "HP와 MP를 차례대로 입력하세요: ";
	cin >> HP >> MP;

	// 입력값이 50 이하일 시 다시 입력받기
	while (1) {
		if (HP <= 50 || MP <= 50) {
			cout << "50 이하는 입력할 수 없습니다. 다시 입력해주세요: ";
			cin >> HP >> MP;
		}
		else {
			break;
		}
	}
	status[0] = HP;
	status[1] = MP;

	cout << "공격력과 방어력을 차례대로 입력하세요: ";
	cin >> AP >> DP;

	//입력값이 0 이하일 시 다시 입력받기
	while (1) {
		if (AP <= 0 || DP <= 0) {
			cout << "0 이하는 입력할 수 없습니다. 다시 입력해주세요: ";
			cin >> AP >> DP;
		}
		else {
			break;
		}
	}
	status[2] = AP;
	status[3] = DP;

	// 이성치 초기화
	setSAN();




	HPPotion = 5, MPPotion = 5;
	cout << "* 포션이 지급되었습니다. (HP, MP 포션 각 5개)" << endl;
	cout << "=============================================" << endl;


	// 메뉴판 무한루프
	int count;

	while (1) {
		cout << "\n";
		cout << "<스탯 관리 시스템>" << endl;
		cout << "1.HP UP" << endl;
		cout << "2.MP UP" << endl;
		cout << "3.공격력 UP" << endl;
		cout << "4.방어력 UP" << endl;
		cout << "5.현재 능력치" << endl;
		cout << "6.Level Up" << endl;
		cout << "0.나가기" << endl;
		cout << "\n";

		cout << "번호 입력 : ";
		cin >> count;

		if (count == 0) {
			cout << "프로그램을 종료합니다." << endl;
			break;
		}

		// 포션 시스템
		setPotion(count, &HPPotion, &MPPotion);


	}
	return 0;
}
