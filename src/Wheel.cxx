/*
Copyright (c) 2026 Joe Davisson.

This file is part of Rendera.

Rendera is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2 of the License, or
(at your option) any later version.

Rendera is distributed in the hope that it will be useful,
state WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Rendera; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301 USA
*/

#include <cmath>

#include <Blend.H>
#include <Bitmap.H>
#include <Group.H>
#include <Inline.H>
#include <Wheel.H>
#include <Widget.H>

#include <FL/Fl_Group.H>

namespace
{
  void cb_change_with_cb(Fl_Widget *, void *data)
  { Wheel *temp = (Wheel *)data; temp->changeWithCB(); }

  void cb_change_hue(Fl_Widget *, void *data)
  { Wheel *temp = (Wheel *)data; temp->changeHue(); }
}

Wheel::Wheel(int x, int y, int w, const char *l)
: Group(x, y, w, w, l)                     
{
  size = w;
  size2 = w / 2;
  size4 = w / 4;
  grip_size = size * 0.05;

  // satval overlaps the hue color wheel
  hue = new Widget(this, 0, 0, size, size, 0, 1, 1, 0);
  hue->callback(cb_change_hue, (void *)this);

  satval = new Widget(this, size4, size4, size2, size2, 0, 1, 1, 0);
  satval->callback(cb_change_with_cb, (void *)this);

  init();

  resizable(0);
  end();
}

Wheel::~Wheel()
{
}

void Wheel::changeHue()
{
  int pos = hue->var;
  int mx = pos % size;
  int my = pos / size; 
  int inner = size2 * 0.8;

  const int md = std::sqrt((mx - size2) * (mx - size2) +
                           (my - size2) * (my - size2));

  if (md < inner - 4)
  {
    hue->redraw();
    satval->redraw();
    this->redraw();
    return;
  }

  changeWithCB();
  this->redraw();
}

void Wheel::change()
{ 
  int pos = hue->var;
  int mx = pos % size;
  int my = pos / size; 
  int center = size2 * 0.8 + (size2 * 0.95 - size2 * 0.8) / 2;
  double mouse_angle = std::atan2(my - size2, mx - size2);
  int h = ((int)(mouse_angle * 244.46) + 1536) % 1536;
  int s = (satval->var % size2) * (255.0 / (size2 - 1));
  int v = (satval->var / size2) * (255.0 / (size2 - 1));
  int r, g, b;

  Blend::hsvToRgb(h, s, v, &r, &g, &b);
  color = makeRgb(r, g, b);

  // hue circle
  bmp_hue->blit(hue->bitmap, 0, 0, 0, 0, bmp_hue->w, bmp_hue->h);

  const int x1 = size2 + center * std::cos(mouse_angle);
  const int y1 = size2 + center * std::sin(mouse_angle);

  Blend::hsvToRgb(h, 255, 255, &r, &g, &b);

  hue->bitmap->rect(x1 - grip_size, y1 - grip_size,
                    x1 + grip_size, y1 + grip_size,
                    makeRgb(0, 0, 0), 192);

  hue->bitmap->rect(x1 - (grip_size - 1), y1 - (grip_size - 1),
                    x1 + (grip_size - 1), y1 + (grip_size - 1),
                    makeRgb(0, 0, 0), 96);

  hue->bitmap->xorRect(x1 - (grip_size - 2), y1 - (grip_size - 2),
                       x1 + (grip_size - 2), y1 + (grip_size - 2));

  hue->bitmap->rectfill(x1 - (grip_size - 3), y1 - (grip_size - 3),
                        x1 + (grip_size - 3), y1 + (grip_size - 3),
                        makeRgb(r, g, b), 0);

  // saturation/value
  hue->bitmap->rect(size4 - 1, size4 - 1, size4 + size2, size4 + size2,
                    makeRgb(0, 0, 0), 192);

  for (int y = 0; y < size2; y++)
  {
    for (int x = 0; x < size2; x++)
    {
      Blend::hsvToRgb(h, std::round(((double)x / size2) * 255),
                      std::round(((double)y / size2) * 255), &r, &g, &b);
      satval->bitmap->setpixelSolid(x, y, makeRgb(r, g, b), 0);
    }
  }

  int x = (satval->var % size2);
  int y = (satval->var / size2);

  if (x < grip_size - 1) { x = grip_size - 1; }
  if (y < grip_size - 1) { y = grip_size - 1; }
  if (x > size2 - grip_size) { x = size2 - grip_size; }
  if (y > size2 - grip_size) { y = size2 - grip_size; }

  satval->bitmap->rect(x - grip_size, y - grip_size,
                       x + grip_size, y + grip_size,
                       makeRgb(0, 0, 0), 192);

  satval->bitmap->rect(x - (grip_size - 1), y - (grip_size - 1),
                       x + (grip_size - 1), y + (grip_size - 1),
                       makeRgb(0, 0, 0), 96);

  satval->bitmap->xorRect(x - (grip_size - 2), y - (grip_size - 2),
                          x + (grip_size - 2), y + (grip_size - 2));

  hue->redraw();
  satval->redraw();
}

void Wheel::changeWithCB()
{
  change();

  // run callback for this group set by parent
  if (callback()) { do_callback(); }
}

int Wheel::getColor()
{
  return color;
}

void Wheel::setColor(const int c)
{
  color = c;
}

void Wheel::update(const int c)
{
  int r = getr(c);
  int g = getg(c);
  int b = getb(c);

  int h, s, v;

  Blend::rgbToHsv(r, g, b, &h, &s, &v);

  double angle = ((M_PI * 2) / 1536) * h;
  int mx = size2 + size2 * 0.875 * std::cos(angle);
  int my = size2 + size2 * 0.875 * std::sin(angle);

  color = c;
  hue->var = mx + size * my;
  satval->var = (int)(s / (255.0 / (size2 - 1))) +
                (int)(v / (255.0 / (size2 - 1))) * size2;
  change();
}

void Wheel::init()
{
  bmp_hue = new Bitmap(size, size);
  const int fltk_color = getFltkColor(FL_BACKGROUND_COLOR);
  const int clear_color = Blend::trans(fltk_color, makeRgb(0, 0, 0), 192);
  bmp_hue->clear(clear_color);

  const int cx = size2;
  const int cy = size2;
  int r, g, b;

  for (int y = 0; y < size; y++)
  {
    for (int x = 0; x < size; x++)
    {
      const int dx = x - cx;
      const int dy = y - cy;
      int dist = std::sqrt(dx * dx + dy * dy);

      double angle = std::atan2(y - size2, x - size2);
      int h = ((int)(angle * 244.46) + 1536) % 1536;

      Blend::hsvToRgb(h, 255, 255, &r, &g, &b);

      if (dist > size2 * 0.8 - 1 && dist < size2 * 0.95 + 1)
      {
        if (dist < size2 * 0.8 || dist > size2 * 0.95)
        {
          bmp_hue->setpixel(x, y, makeRgb(0, 0, 0));
        }
          else
        {
          bmp_hue->setpixel(x, y, makeRgb(r, g, b));
        }
      }
    }
  }
}


