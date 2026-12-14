/*
Copyright (c) 2026 Joe Davisson.

This file is part of Rendera.

Rendera is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2 of the License, or
(at your option) any later version.

Rendera is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Rendera; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301 USA
*/

#ifndef WHEEL_H
#define WHEEL_H

#include "Bitmap.H"
#include "Group.H"

class Bitmap;
class Group;
class Widget;

class Wheel : public Group
{
public:
  Wheel(int, int, int, const char *);
  ~Wheel();

  void changeHue();
  void change();
  void changeWithCB();
  int getColor();
  void setColor(const int);
  void update(const int);
  void init();

private:
  Widget *hue;
  Widget *satval;

  int color;
  int size, size2, size4;
  int grip_size;
  Bitmap *bmp_hue = nullptr;
};

#endif

