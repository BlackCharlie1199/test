#include <iostream>
#include "OperationCenter.h"
#include "DataCenter.h"
#include "../monsters/Monster.h"
#include "../towers/Tower.h"
#include "../towers/Bullet.h"
#include "../bombs/Bomb.h"
#include "../Player.h"
#include "../Hero.h"
#include "../Frog.h"
#include "../Boss.h"

void OperationCenter::update() {
	// Update monsters.
	//_update_monster();
	// Update towers.
	//_update_tower();
	// Update tower bullets.
	//_update_towerBullet();
	// If any bullet overlaps with any monster, we delete the bullet, reduce the HP of the monster, and delete the monster if necessary.
	//_update_monster_towerBullet();
	// If any monster reaches the end, hurt the player and delete the monster.
	//_update_monster_player();
	// As long as monster reaches hero, monster dies
	//_update_monster_hero();
	_update_bombs();
	_update_frog_boss();
	//bullet
	_update_bossBullet();
}

//bullet
void OperationCenter::_update_bossBullet() {
	std::vector<Bullet*> &bossBullets = DataCenter::get_instance()->bossBullets;
	for(Bullet *bossBullet : bossBullets){
		bossBullet->update();
	}
	for(size_t i = 0; i < bossBullets.size(); ++i) {
		if(bossBullets[i]->get_delete() == true) {
			delete bossBullets[i];
			bossBullets.erase(bossBullets.begin() + i);
			--i;
		}
	}
}

void OperationCenter::_update_monster() {
	std::vector<Monster*> &monsters = DataCenter::get_instance()->monsters;
	for(Monster *monster : monsters)
		monster->update();
}
/*
void OperationCenter::_update_tower() {
	std::vector<Tower*> &towers = DataCenter::get_instance()->towers;
	for(Tower *tower : towers)
		tower->update();
}*/

/*void OperationCenter::_update_towerBullet() {
	std::vector<Bullet*> &towerBullets = DataCenter::get_instance()->towerBullets;
	for(Bullet *towerBullet : towerBullets)
		towerBullet->update();
	// Detect if a bullet flies too far (exceeds its fly distance limit), which means the bullet lifecycle has ended.
	for(size_t i = 0; i < towerBullets.size(); ++i) {
		if(towerBullets[i]->get_fly_dist() <= 0) {
			delete towerBullets[i];
			towerBullets.erase(towerBullets.begin() + i);
			--i;
		}
	}
}*/

void OperationCenter::_update_bombs() {
	std::vector<Bomb*> &bombs = DataCenter::get_instance()->bombs;
	for (Bomb *bomb : bombs)
		bomb->update();
	for (size_t i = 0; i < bombs.size(); i++) {
		if (bombs[i]->isExploded()) {
			delete bombs[i];
			bombs.erase(bombs.begin() + i);
			--i;
		}
	}
}

// change this function
void OperationCenter::_update_frog_boss() {
	DataCenter *DC = DataCenter::get_instance();
	Boss* boss = DC->boss;
	Frog* frog = DC->frog;
	if (!boss->isInvincible()) {
		if (boss->shape->overlap(*(frog->getAttackShape())) && frog->isAttack() && !frog->slashHit()) {
			std::cout << "call function!!\n";
			boss->hit(frog->shape->center_x());
			frog->bounce();
		}
	}
}

void OperationCenter::_update_monster_towerBullet() {
	DataCenter *DC = DataCenter::get_instance();
	std::vector<Monster*> &monsters = DC->monsters;
	std::vector<Bullet*> &towerBullets = DC->towerBullets;
	for(size_t i = 0; i < monsters.size(); ++i) {
		for(size_t j = 0; j < towerBullets.size(); ++j) {
			// Check if the bullet overlaps with the monster.
			if(monsters[i]->shape->overlap(*(towerBullets[j]->shape))) {
				// Reduce the HP of the monster. Delete the bullet.
				monsters[i]->HP -= towerBullets[j]->get_dmg();
				delete towerBullets[j];
				towerBullets.erase(towerBullets.begin() + j);
				--j;
			}
		}
	}
}

void OperationCenter::_update_monster_player() {
	DataCenter *DC = DataCenter::get_instance();
	std::vector<Monster*> &monsters = DC->monsters;
	Player *&player = DC->player;
	for(size_t i = 0; i < monsters.size(); ++i) {
		// Check if the monster is killed.
		if(monsters[i]->HP <= 0) {
			// Monster gets killed. Player receives money.
			player->coin += monsters[i]->get_money();
			delete monsters[i];
			monsters.erase(monsters.begin() + i);
			--i;
			// Since the current monsster is killed, we can directly proceed to next monster.
			break;
		}
		// Check if the monster reaches the end.
		if(monsters[i]->get_path().empty()) {
			delete monsters[i];
			monsters.erase(monsters.begin() + i);
			player->HP--;
			--i;
		}
	}
}

void OperationCenter::_update_monster_hero() {
	DataCenter *DC = DataCenter::get_instance();
	std::vector<Monster *> &monsters = DC->monsters;
	for (size_t i = 0; i < monsters.size(); ++i) {
		if (monsters[i]->shape->overlap(*(DC->hero->shape))) {
			monsters[i]->HP = 0;
		}
	}
}

void OperationCenter::draw() {
	//_draw_monster();
	//_draw_tower();
	//_draw_towerBullet();
	_draw_bomb();
	_draw_bossBullet();
}

//bullet
void OperationCenter::_draw_bossBullet() {
	std::vector<Bullet*> &bossBullets = DataCenter::get_instance()->bossBullets;
	for(Bullet *bossBullet : bossBullets){
		bossBullet->draw();
	}
}

void OperationCenter::_draw_monster() {
	std::vector<Monster*> &monsters = DataCenter::get_instance()->monsters;
	for(Monster *monster : monsters)
		monster->draw();
}

void OperationCenter::_draw_tower() {
	std::vector<Tower*> &towers = DataCenter::get_instance()->towers;
	for(Tower *tower : towers)
		tower->draw();
}

void OperationCenter::_draw_towerBullet() {
	std::vector<Bullet*> &towerBullets = DataCenter::get_instance()->towerBullets;
	for(Bullet *towerBullet : towerBullets)
		towerBullet->draw();
}

void OperationCenter::_draw_bomb() {
	std::vector<Bomb*> &bombs = DataCenter::get_instance()->bombs;
	for (Bomb *bomb : bombs)
		bomb->draw();
}