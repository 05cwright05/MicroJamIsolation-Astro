#pragma once
#include <iostream>
// specifically for entities that need that sweet sweet gravity
class Entity {
  private:
    float vertical_velocity;
    float vertical_acceleration;
    bool jumping;
  public:
    float x;
    float y;
    int width;
    int height;
    float jump_height;
    float acceleration_factor;
    int ticks_on_ground;

    Entity(float x_pos, float y_pos, int init_width, int init_height) {
      std::cout << "made jawn" << std::endl;
      vertical_acceleration = 0.0f;
      vertical_velocity = 0.0f;
      x = x_pos;
      y = y_pos;
      width = init_width;
      height = init_height;
      ticks_on_ground = 0; // to prevent vibrating lowkey no idea ngl
      acceleration_factor = .1f;
      jump_height = 20.0f;
      jumping = false;
    }
    void handleGravity(int playAreaHeight) {
      std::cout << "HEIGHT OF player" << height<<std::endl;
      // if we are in the air or if we are trying to jump (to prevent reset)
      if (y < playAreaHeight - height || jumping) {
        std::cout << "WE ARE GOING DOWN DOWN DOWN" << std::endl;
        std::cout << acceleration_factor << std::endl;
        std::cout << vertical_acceleration << std::endl;
        vertical_acceleration += acceleration_factor;
        std::cout << vertical_acceleration<<std::endl;
        ticks_on_ground = 0;
      } else {
        //reset to 0 when touch ground??
        std::cout << "WE ARE ON THE GROUND BABY" << std::endl;
        vertical_acceleration = 0;
        vertical_velocity = 0;
        ticks_on_ground++;
      }
      vertical_velocity += vertical_acceleration;
      std::cout << "VERT VELO" << vertical_velocity;
      //std::cout << playerPosition.y << std::endl;
      // basically if are going to move past the ground correct that and move the smaller amount
      if (vertical_velocity > playAreaHeight - height - y) {
        // if velocity is bigger than the distance just move us to the ground and nothing more
        y += playAreaHeight - height - y;
      } else {
        //in the case that we are far enough just apply velocity
        y += vertical_velocity;
      }
      jumping = false; // reset jump after applying gravity
    }
    void handleJump(int playAreaHeight) {
      // make sure that jawn is touching the ground
      std::cout << "HANDLING JUMP" << std::endl;
      if (y >= playAreaHeight - height && ticks_on_ground > 2) {
        std::cout << "JUMPING BABY" << std::endl;
        vertical_velocity -= jump_height, jumping = true;
        ticks_on_ground = 0;
      }
    }
};