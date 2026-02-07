#include "Entity.h"
class Player: public Entity {
  private:
    float speed;
  public:
    int health;
    //basically when making a player also make its underlying entity
    Player(float x_pos, float y_pos, int init_width, int init_height, int player_health = 100, float player_speed = 5.0f) : Entity(x_pos, y_pos, init_width, init_height) {
      health = player_health;
      speed = player_speed;
    }

    void moveLeft() {
      x -= speed;
    }
    void moveRight() {
      x += speed;
    }
};