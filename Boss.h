#ifndef BOSS_H_INCLUDED
#define BOSS_H_INCLUDED
#include "Object.h"
#include<map>
#include<string>
#include <allegro5/allegro.h>
#include "towers/Bullet.h"
#include "shapes/Point.h"

namespace BossSetting{
    extern std::string boss_bullet_img_path;
    extern std::string boss_bulletscreen_img_path;
};

enum class BossState {
	RUN,
    HIT,
    IDLE,
    DASH,
    FALL,
    BOSSSTATE_NUM
};

class Boss : public Object
{
public:
    void init();
    void update();
    void draw() override;
    void hit(int sourceX);
    bool isInvincible() {return invincible;}
    //hp
    int get_hp(){return HP;}
private:
    BossState state = BossState::IDLE;
    std::map<BossState,std::string>gifPath;
    double speedX, speedY;
    bool invincible = false;
    int hitCount = 0, bombs = 0;
    ALLEGRO_TIMER *bombCooldown;
    void move_and_throwBombs();

    int mode = 1;
    int HP = 100;
    double ax = 0,ay = 0;

    //dash
    double dash_speed = 30;
    double dash_angle;
    double cul_time;
    double cul = 0;
    double charge_time;
    double charge = 0;
    bool is_dash = 0;
    bool change_dash_speed = 0;
    bool dash_init = 0;
    bool is_on_wall = 0;
    bool on_floor = 1;
    bool dashing = 0;

    //bullet
    double shoot_freq = 30;
    double freq1 = 300;
    double freq2 = 300;
    double freq3 = 300;

    Bullet *boss_create_bullet(Object *target);
    Bullet *boss_create_bulletscreen(Point& target);

    void bullet1();
    void bullet2();
    void bullet3();
};

#endif