#pragma once
#include "../headers/globalvar.hpp"
#include "../headers/ops.hpp"
#include <algorithm>
#include <iostream>
#include <cmath>
#include <memory>
#include <execution>
#include <windows.h>
#include <iostream>
#include <string>

void SwitchFont(FT_Face font);

void InitializeRenderOperations(GlobalParams* m);
void DeInitializeRenderOperations();


enum GradientDirection {
	GradientLeftRight,
	GradientTopBottom
};

int PlaceString(GlobalParams* m, int size, const char* inputstr, uint32_t locX, uint32_t locY, uint32_t color);
int PlaceStringShadow(GlobalParams* m, int size, const char* inputstr, uint32_t locX, uint32_t locY, uint32_t color);

void CircleGenerator(GlobalParams* m, int circleDiameter, int locX, int locY, uint32_t color, bool onlyUnderToolbar);

void drawLine(GlobalParams* m, int startX, int startY, int len, bool horizontal, uint32_t color, float opacity);
void dDrawFilledRectangle(GlobalParams* m, int xloc, int yloc, int width, int height, uint32_t color, float opacity);
void PlaceFromAtlas(GlobalParams* m, GLAtlasTxt element, int sourceX, int sourceY, int destX, int destY, int width, int height, uint32_t color_tint, float opacity);

void boxBlur(GlobalParams* m, uint32_t kernelSize, int mode, int startOffset, int vsize);
void gaussian_blur(GlobalParams* m, int lW, int lH, double sigma, uint32_t offX, uint32_t offY);

void DrawMenuShadow(float x, float y, float w, float h, float radius, float blur, float alpha);

void dDrawRoundedFilledRectangle(GlobalParams* m, int xloc, int yloc, int width, int height, uint32_t color, float opacity);

void dDrawRectangle(GlobalParams* m, int xloc, int yloc, int width, int height, uint32_t color, float opacity);
void dDrawRoundedRectangle(GlobalParams* m, int xloc, int yloc, int width, int height, uint32_t color, float opacity);

void dDrawDoubleBorder(GlobalParams* m, int xloc, int yloc, int width, int height, uint32_t color, float opacity, float hl_opacity = 0.3f);