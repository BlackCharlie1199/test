#include "DataCenter.h"
#include <cstring>
#include "../Level.h"
#include "../Player.h"
#include "../monsters/Monster.h"
#include "../towers/Tower.h"
#include "../towers/Bullet.h"
#include "../Hero.h"
#include "../Frog.h"
#include "../Boss.h"
#include "../bombs/Bomb.h"
// fixed settings
namespace DataSetting {
	constexpr double FPS = 60;
	constexpr int window_width = 1850;
	constexpr int window_height = 1080;
	constexpr int game_field_length = 600;
	constexpr int game_floor = 810;
}

DataCenter::DataCenter() {
	this->FPS = DataSetting::FPS;
	this->window_width = DataSetting::window_width;
	this->window_height = DataSetting::window_height;
	this->game_field_length = DataSetting::game_field_length;
	this->game_floor = DataSetting::game_floor;
	memset(key_state, false, sizeof(key_state));
	memset(prev_key_state, false, sizeof(prev_key_state));
	mouse = Point(0, 0);
	memset(mouse_state, false, sizeof(mouse_state));
	memset(prev_mouse_state, false, sizeof(prev_mouse_state));
	player = new Player();
	level = new Level();
	hero = new Hero();
	frog = new Frog();
	boss = new Boss();
}

DataCenter::~DataCenter() {
	delete player;
	delete level;
	delete hero;
	delete boss;
	delete frog;
	for(Monster *&m : monsters) {
		delete m;
	}
	for(Tower *&t : towers) {
		delete t;
	}
	for(Bullet *&b : towerBullets) {
		delete b;
	}
	for (Bomb *&b : bombs) {
		delete b;
	}
	for(Bullet *&b : bossBullets) {
		delete b;
	}
}
