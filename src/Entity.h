#pragma once
class Entity {
  protected:
    float x;
    float y;
    int width;
    int height;
    Entity(float x_pos, float y_pos, int init_width, int init_height) {
      x = x_pos;
      y = y_pos;
      width = init_width;
      height = init_height;
    }
};