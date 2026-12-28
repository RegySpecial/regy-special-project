#include "../../../../../src/definition/lib/c++/typeConstraints/operatorOverloading/arithmetic.hpp"
#include <stdio.h>

class vector
{
  private:
    int x,
        y,
        z;
  public:
    vector(int x, int y, int z)
    {
      this->x = x;
      this->y = y;
      this->z = z;
    }
    inline int getX() const
    {
      return this->x;
    }
    inline int getY() const
    {
      return this->y;
    }
    inline int getZ() const
    {
      return this->z;
    }
    inline void setX(int x)
    {
      this->x = x;
    }
    inline void setY(int y)
    {
      this->y = y;
    }
    inline void setZ(int z)
    {
      this->z = z;
    }
    vector operator-(vector sourceVector)
    {
      return vector(this->x - sourceVector.x, this->y - sourceVector.y, this->z - sourceVector.z);
    }
};

template<typename coso>
requires subtractionOverloading<coso, coso>
void print(coso a)
{
  printf("address: %p\n", &a);
}

int main()
{
  vector a(1, 2, 3), b(3, 4, 5), c = a.operator-(b);
  printf("Vector x:%d, y:%d, z:%d\n", c.getX(), c.getY(), c.getZ());
  print<vector>(a);
  return 0;
}