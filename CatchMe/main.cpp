/*
* Catch Aziefa If You Can
* Game kejar-kejaran antara 'hero' dan 'enemy'
* hero harus mengejar enemy yang bergerak secara acak
* bila hero berhasil menangkap enemy, skor akan bertambah
* 
* Kontrol
* - ESC			keluar
* - Panah		pergerakan
* 
*/

#include <iostream>
#include <conio.h>
#include <cstdlib>
#include <ctime>

#include "cursor.h"

using namespace std;
using namespace cur;

int main()
{
	system("title Catch Aziefa If You Can"); // mengubah judul jendela console
	
	// koordinat hero
	short heroX = 30;
	short heroY = 12;

	// koordinat enemy
	short enemX = 30;
	short enemY = 5;

	// arah pergerakan disimbolkan dengan 4 karakter:
	// U	atas
	// D	bawah
	// L	kiri
	// R	kanan
	char heroDir = ' ';		// hero
	char enemDir = 'U';		// enemy

	short tick = 0;			// counter perulangan
	int score = 0;			// skor

	srand((unsigned int)time(NULL));

	while (true)
	{
		system("cls");

		// menggambar garis bawah
		setcolor(5, 8); // modifikasi warna garis
		gotoxy(1, 29);
		for(int i = 0; i < 60; ++i)
			cout << char(176); // Modifikasi karakter garis

		// menggambar enemy
		if (enemDir == 'U' && enemY > 2) enemY--;
		if (enemDir == 'L' && enemX > 2) enemX--;
		if (enemDir == 'D' && enemY < 28) enemY++;
		if (enemDir == 'R' && enemX < 59) enemX++;

		gotoxy(enemX, enemY);
		setcolor(5, 2); // Modifikasi warna enemy
		cout << char(90); // Modifikasi karakter enemy

		// menggambar hero
		if (heroDir == 'U' && heroY > 1) heroY--;
		if (heroDir == 'L' && heroX > 1) heroX--;
		if (heroDir == 'D' && heroY < 28) heroY++;
		if (heroDir == 'R' && heroX < 59) heroX++;

		gotoxy(heroX, heroY);
		setcolor(9, 4); // Modifikasi warna hero
		cout << char(65); // Modifikasi karakter hero

		// menampilkan 'press ESC to exit
		gotoxy(1, 30);
		setcolor(7, 0);
		cout << "press ";
		setcolor(0, 7);
		cout << " ESC ";
		setcolor(7, 0);
		cout << " to exit";

		// menampilkan score
		gotoxy(50, 30);
		setcolor(3, 0);
		cout << "score: ";
		setcolor(10, 0);
		cout << score << ' ';

		// mendeteksi apakah posisi hero dan enemy sama
		if (heroX == enemX && heroY == enemY)
		{
			// tambahkan score
			score++;
			Beep(600, 300); // modifikasi suara beep saat menang

			// reset posisi hero dan enemy
			heroX = 30;
			heroY = 12;
			enemX = 30;
			enemY = 5;

			// reset arah hero dan enemy
			heroDir = ' ';
			enemDir = ' ';
		}

		// mendeteksi input dari keyboard
		// fungsi _kbhit() memungkinkan agar perulangan
		// tetap berjalan tanpa tertahan oleh penekanan tombol
		if (_kbhit())
		{
			char key = _getch();
			if (key == 27) break;
			if (key == 'a') heroDir = 'U';  // modifikasi kontrol hero menjadi a
			if (key == 'z') heroDir = 'L'; // modifikasi kontrol hero menjadi z
			if (key == 'f') heroDir = 'D'; // modifikasi kontrol hero menjadi f
			if (key == 'b') heroDir = 'R'; // modifikasi kontrol hero menjadi b
		}

		// tiap 5x tick
		// acak arah pergerakan enemy
		tick++;
		if (tick >= 5)
		{
			int rnd = rand() % 12 + 1;
			if (rnd < 4) enemDir = 'U';
			else if (rnd < 7) enemDir = 'D';
			else if (rnd < 10) enemDir = 'L';
			else enemDir = 'R';

			tick = 0;
		}

		Sleep(300); // modifikasi kecepatan pergerakan
	}
	
	return 0;
}