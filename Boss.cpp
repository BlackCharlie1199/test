#include <ctime>
#include <vector>
#include <cmath>
#include <cstdlib>
#include "data/GIFCenter.h"
#include "data/DATACenter.h"
#include "data/SOUNDCenter.h"
#include "shapes/Rectangle.h"
#include "shapes/Point.h"
#include "Frog.h"
#include "Boss.h"
#include "bombs/Bomb.h"
#include "towers/Bullet.h"


namespace BossSetting {
	static constexpr char gif_root_path[40] = "./assets/gif/Boss/";
	static constexpr char dir_path_postfix[][15] = {
		"Run", "Hit", "Idle", "Dash", "Fall"
	};
    static constexpr int bomb_number = 3;

    constexpr double jump_height = 200;
    constexpr double jump_time_to_peak = 22;
    constexpr double jump_time_to_descent = 20;
    constexpr double jump_velocity = ((2 * jump_height) / jump_time_to_peak) * -1;
    constexpr double jump_gravity = ((2 * jump_height) / (jump_time_to_peak * jump_time_to_peak));
    constexpr double fall_gravity = ((2 * jump_height) / (jump_time_to_descent * jump_time_to_descent));
    //bullet
    std::string boss_bullet_img_path = "./assets/image/bullet/boss_bullet.png";
    std::string boss_bulletscreen_img_path = "./assets/image/bullet/boss_bulletscreen.png";
    constexpr char attack_sound_path[] = "./assets/sound/Arrow.wav";
}

void Boss::init(){
    for(int i=0;i<static_cast<int>(BossState::BOSSSTATE_NUM);++i){
        char buffer[50];
        sprintf(buffer,"%smaskDude_%s.gif",
        BossSetting::gif_root_path,
        BossSetting::dir_path_postfix[static_cast<int>(i)]);
        gifPath[static_cast<BossState>(i)] = std::string{buffer};
    }
    GIFCenter *GIFC = GIFCenter::get_instance();
    ALGIF_ANIMATION *gif = GIFC->get(gifPath[state]);
    DataCenter *DC = DataCenter::get_instance();
        shape.reset(new Rectangle{DC->window_width/10 - gif->width/2,
                              DC->game_floor-gif->height,
                              DC->window_width/10 + gif->width/2,
                              DC->game_floor});
    mode = 3;
    //dash
    cul_time = 3*DC->FPS;
    charge_time = DC->FPS;
    
    
    speedX = 0, speedY = 0;
    bombCooldown = al_create_timer(1 / DC->FPS);
    al_start_timer(bombCooldown);
    srand(time(NULL));
}

void Boss::update(){
    DataCenter *DC = DataCenter::get_instance();
    GIFCenter *GIFC = GIFCenter::get_instance();
    ALGIF_ANIMATION *gif = GIFC->get(gifPath[state]);

    constexpr double gravity = 0.5;
    constexpr double fricition = 0.95;
    ax = 0, ay = 0;
    double frog_x = DC->frog->shape->center_x();
    double frog_y = DC->frog->shape->center_y();

    if (mode == 1 && state != BossState::HIT) {
        if(shape->center_x()>frog_x){
            speedX = -1;
        }
        else{
            speedX = 1;
        }
        if(!on_floor&&!dashing){
            if(speedY>=0){
                ay = BossSetting::fall_gravity;
            }
            else{
                ay = BossSetting::jump_gravity;
            }
        }

        //std::cout << pow(std::abs(shape->center_x()-frog_x),2) << std::endl;
        if(pow(std::abs(shape->center_x()-frog_x),2) + pow(std::abs(shape->center_y()-frog_y),2)<=360000){
            cul++;
        }
        //std::cout << "cul: "  << cul << std::endl;
        if(cul>=cul_time){
            is_dash = 1;
            //std::cout << "is_dash: " << is_dash << std::endl; 
            speedX = 0;
            speedY = 0;
            charge++;
            if(charge>=charge_time){
                is_dash = 0;
                dashing = 1;
                if(change_dash_speed==0){
                    dash_angle = atan2(frog_y - shape->center_y(),frog_x - shape->center_x());
                    speedX = dash_speed*cos(dash_angle);
                    speedY = dash_speed*sin(dash_angle);
                    //std::cout << "angel: " << dash_angle << std::endl;
                    change_dash_speed = 1;
                }
                else{
                    speedX = dash_speed*cos(dash_angle);
                    speedY = dash_speed*sin(dash_angle);
                }
                if(pow(std::abs(shape->center_x()-frog_x),2) + pow(std::abs(shape->center_y()-frog_y),2)<=800){
                    speedX = 0;
                    speedY = 0;
                    cul = 0;
                    charge = 0;
                    change_dash_speed = 0;
                    dashing = 0;
                }
                if(is_on_wall){
                    cul = 0;
                    charge = 0;
                    change_dash_speed = 0;
                    dashing = 0;
                }
            }
        }

        is_on_wall = 0;
        on_floor = 0;

        //update speed
        if(state!=BossState::DASH){
            speedX += ax; 
            speedY += ay;
        }

        //std::cout << "speedX: " << speedX << std::endl;
        //std::cout << "speedY: " << speedX << std::endl;

        //set boundary
        if(shape->center_x()<=50){
            speedX = std::abs(speedX);
            is_on_wall = 1;
            //std::cout << "L:speedX: " << speedX << std::endl;
        }
        if(shape->center_x()>=DC->window_width-50){
            speedX = -std::abs(speedX);
            is_on_wall = 1;
            //std::cout << "R:speedX: " << speedX << std::endl;
        }
        if(shape->center_y()<=50){
            speedY = 8;
            is_on_wall = 1;
            //std::cout << "U:speedY: " << speedY << std::endl;
        }
        if(shape->center_y()>=DC->game_floor-64&&state==BossState::FALL){
            speedY = 0;
            on_floor = 1;
            is_on_wall = 1;
            //std::cout << "D:speedY: " << speedY << std::endl;
        }
        if(shape->center_y()>=DC->game_floor-64){
            on_floor = 1;
            //std::cout << "D:speedY: " << speedY << std::endl;
        }

        //update pos
        shape->update_center_y(shape->center_y() + speedY);
        shape->update_center_x(shape->center_x() + speedX);
        
        //std::cout << "is_dash: " << is_dash << std::endl;
        if(is_dash){
            //std::cout << "state: 3" << std::endl;
            state = BossState::DASH;
        }
        else if(on_floor==0&&speedY>0){
            state = BossState::FALL;
        }
        else if(speedX==0&&speedY==0){
            //std::cout << "state: 2" << std::endl;
            state = BossState::IDLE; 
        }
        else{
            //std::cout << "state: 0" << std::endl;
            state = BossState::RUN;
        }
        if (hitCount >= 10) {
            mode = 2;
        }
    }
    else if (mode == 2) {
        move_and_throwBombs();
    }
    else if(mode==3){
        if(shoot_freq>0){
            shoot_freq--;
        }
        else if(DC->frog){
            DataCenter *DC = DataCenter::get_instance();
	        SoundCenter *SC = SoundCenter::get_instance();
            Object *target = (Object*)DC->frog;
	        DC->bossBullets.emplace_back(boss_create_bullet(target));
	        SC->play(BossSetting::attack_sound_path, ALLEGRO_PLAYMODE_ONCE);
            shoot_freq = 30;
        }
        if(freq1>0){
            freq1--;
        }
        else{
            DataCenter *DC = DataCenter::get_instance();
	        SoundCenter *SC = SoundCenter::get_instance();
            for(int i=0;i<10;i++){
                double angle = 3.14*36*i/180;
                Point target{shape->center_x()+cos(angle),shape->center_y()+sin(angle)};
                DC->bossBullets.emplace_back(boss_create_bulletscreen(target));
            }
            SC->play(BossSetting::attack_sound_path, ALLEGRO_PLAYMODE_ONCE);
            freq1 = 300;
        }
    }

    if (state == BossState::HIT) {
        double r_h = gif->height / 2;

        if (shape->center_y() + r_h < DC->game_floor) {
            speedY += gravity;
        } else if (speedY > 0) {
            speedY = 0;
            shape->update_center_y(DC->game_floor - r_h);
        }
        
        speedX *= fricition;

        shape->update_center_x(shape->center_x() + speedX);
        shape->update_center_y(shape->center_y() + speedY);
    }
}

void Boss::draw(){
    GIFCenter *GIFC = GIFCenter::get_instance();
    ALGIF_ANIMATION *gif = GIFC->get(gifPath[state]);

    algif_draw_gif(gif,
                   shape->center_x() - gif->width/2,
                   shape->center_y() - gif->height/2,
                   0);
    if (state == BossState::HIT) {
        if (gif->display_index == gif->frames_count - 1) {
            state = BossState::IDLE;
        }
    }
}

void Boss::hit(int sourceX) { 
    if (state == BossState::HIT) return;
    ++hitCount; 
    state = BossState::HIT;

    if (sourceX < shape->center_x()) {
        speedX = 10;
    } else {
        speedX = -10;
    }
    speedY = -10;
};

void Boss::move_and_throwBombs() {
    DataCenter *DC = DataCenter::get_instance();
    if (al_get_timer_count(bombCooldown) <= 80 || DC->bombs.size() > 10) {
        return;
    }
    GIFCenter *GIFC = GIFCenter::get_instance();
    ALGIF_ANIMATION *gif = GIFC->get(gifPath[state]);

    Frog *frog = DC->frog;
    // every time boss throws 3 bombs, it will teleport to another place 
    if (bombs == 0) {
        double newY = std::max(rand() % (DC->window_height / 3), gif->height / 2);
        shape->update_center_x(frog->shape->center_x());
        shape->update_center_y(newY);
    }
    al_set_timer_count(bombCooldown, 0);
    // refer to the setting in bomb
    double upTime = 20;
    double g = 2 * 100 / (13.0 * 13.0);
    double dropTime = sqrt(2 * (DC->window_height / 2 - shape->center_y() - gif->height / 2 - 100) / g);
    double flyTime = upTime + dropTime;
    // throw bombs
    DC->bombs.emplace_back(new Bomb {Point{shape->center_x(), shape->center_y() - gif->height / 2}, 
                                     (frog->shape->center_x() - shape->center_x()) / flyTime});
    ++bombs;
    bombs %= BossSetting::bomb_number;
}

//bullet
Bullet *Boss::boss_create_bullet(Object *target) {
	const Point &p = Point(shape->center_x(), shape->center_y());
	const Point &t = Point(target->shape->center_x(), target->shape->center_y());
	return new Bullet(p, t, BossSetting::boss_bullet_img_path, 480, 4);
}

Bullet *Boss::boss_create_bulletscreen(Point& target) {
	const Point &p = Point(shape->center_x(), shape->center_y());
	const Point &t = target;
	return new Bullet(p, t, BossSetting::boss_bulletscreen_img_path, 600, 4);
}
