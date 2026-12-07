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

#include <FL/fl_draw.H>
#include <FL/Fl_Group.H>
#include <FL/Fl_Nice_Slider.H>

#include "Slider.H"

Slider::Slider(Fl_Group *g, int x, int y, int w, int h, const char *label)
: Fl_Nice_Slider(x, y, w, h, label)
{
  int ww = 0, hh = 0;
  group = g;
  clear_visible_focus();
  type(FL_HOR_NICE_SLIDER);
  align(FL_ALIGN_CENTER | FL_ALIGN_LEFT);
  step(1, 1);
  labelfont(FL_HELVETICA_BOLD_ITALIC);
  labelcolor(fl_color_average(FL_FOREGROUND_COLOR, FL_BACKGROUND2_COLOR, 0.8));
  labelsize(14);
  measure_label(ww, hh);
  resize(group->x() + x + ww + 2, group->y() + y, w - ww - 2, h);
}

Slider::~Slider()
{
}

void Slider::draw()
{
  unsigned char r, g, b;
  Fl::get_color(FL_FOREGROUND_COLOR, r, g, b);

  Fl::set_color(FL_FOREGROUND_COLOR, FL_BACKGROUND2_COLOR);
  Fl_Nice_Slider::draw();
  Fl::set_color(FL_FOREGROUND_COLOR, r, g, b);
}

