#include <iostream>
#include "Bomb.h"
#include "../Boss.h"
#include "../Frog.h"
#include "../data/GIFCenter.h"
#include "../data/DATACenter.h"
#include "../shapes/Circle.h"
#include "../data/ImageCenter.h"

namespace BombSetting {
	static constexpr char gif_root_path[40] = "./assets/gif/Bomb";
	static constexpr char dir_path_postfix[][15] = {
		"Walk", "Idle","Explode", "Held"
	};
    constexpr double ascend_height = 100;
    constexpr double ascend_time = 15;
    constexpr double descend_time = 13;
    constexpr double ascend_velocity = ((2 * ascend_height) / ascend_time) * -1;
    constexpr double ascend_gravity = ((2 * ascend_height) / (ascend_time * ascend_time));
    constexpr double descend_gravity = ((2 * ascend_height) / (descend_time * descend_time));
    constexpr double walk_speed = 2.0;
}

Bomb::Bomb(const Point &p, double speedX): speedX{speedX} {
    GIFCenter *GIFC = GIFCenter::get_instance();
    for(int i=0;i < static_cast<int>(BombState::BOMBSTATE_NUM);++i){
        char buffer[60];
        sprintf(buffer,"%s/bomb_%s.gif",
        BombSetting::gif_root_path,
        BombSetting::dir_path_postfix[static_cast<int>(i)]);
        gifPath[static_cast<BombState>(i)] = std::string{buffer};
    }
    ALGIF_ANIMATION *gif = GIFC->get(gifPath[state]);
    shape.reset(new Circle{p.x, p.y, static_cast<double>(gif->width / 2)});
    explode = false;
    speedY = BombSetting::ascend_velocity;
    friendly = false;
}

void Bomb::update() {
    DataCenter *DC = DataCenter::get_instance();
    GIFCenter *GIFC = GIFCenter::get_instance();
    ALGIF_ANIMATION *gif = GIFC->get(gifPath[state]);
    Frog *frog = DC->frog;
    double r = gif->width / 2;

    if (state != BombState::HELD) {
        if (frog->shape->center_x() > shape->center_x() && state == BombState::WALK) {
            speedX = BombSetting::walk_speed;
        } else if (state == BombState::WALK) {
            speedX = -BombSetting::walk_speed;
        }
        // general physics
        if (shape->center_y() < DC->game_floor) {
            double g = BombSetting::ascend_gravity;
            if (speedY >= 0) {
                g = BombSetting::descend_gravity;
            }
            speedY += g;
        } else {
            shape->update_center_y(DC->game_floor);
            speedY *= - 0.5;

            if (std::abs(speedY) <= 2) {
                speedY = 0;
                speedX *= 0.9;
                state = BombState::WALK;
            }
        }

        if (shape->center_x() - r < 0) {
            shape->update_center_x(0 + r);
            speedX *= -1;
        } else if (shape->center_x() + r > DC->window_width) {
            shape->update_center_x(DC->window_width - r);
            speedX *= -1;
        }
    } 


    // hold
    if (DC->key_state[ALLEGRO_KEY_E] && !frog->hold() && shape->overlap(*(frog->shape))) {
        frog->hold() = true;
        friendly = true;
        state = BombState::HELD;
    }

    // throw
    if (DC->mouse_state[2] && state == BombState::HELD) {
        Boss *boss = DC->boss;
        state = BombState::EXPLODE;

        double targetX = boss->shape->center_x();
        double targetY = boss->shape->center_y();
        double startX = shape->center_x();
        double startY = shape->center_y();
        double dx = targetX - startX;
        double dy = targetY - startY;
        double speed_heuristic = 15.0; 
        double t = std::abs(dx) / speed_heuristic;
        if (t < 10) t = 10;
        speedX = dx / t;

        double g = BombSetting::ascend_gravity;
        speedY = (dy - 0.5 * g * t * t) / t;
    }

    if (state == BombState::HELD) {
        speedX = 0;
        speedY = 0;
        shape->update_center_x(frog->shape->center_x());
        shape->update_center_y(frog->shape->center_y() - frog->getHegith() / 2);
    } else {
        shape->update_center_x(shape->center_x() + speedX);
        shape->update_center_y(shape->center_y() + speedY);
    }


}

void Bomb::draw(){
    GIFCenter *GIFC = GIFCenter::get_instance();
    ALGIF_ANIMATION *gif = GIFC->get(gifPath[state]);
    Frog *frog = DataCenter::get_instance()->frog;
    algif_draw_gif(gif,
                   shape->center_x() - gif->width/2,
                   shape->center_y() - gif->height/2,
                   0);
    if (state == BombState::EXPLODE && gif->display_index == gif->frames_count - 1) {
        explode = true;
        frog->hold() = false;
    }
}
