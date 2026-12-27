
#include "rendering.hpp"
#include <vector>
#include <thread>
#include <time.h>
#include <wincodec.h>
#include "renderops.hpp"
#include "render_ui.hpp"

#define max(a,b)            (((a) > (b)) ? (a) : (b))
#define min(a,b)            (((a) < (b)) ? (a) : (b))


void RenderToolbarIcon(GlobalParams* m, int index, int locationX, uint32_t color, uint32_t selectedColor) {
	ToolbarButtonItem* item = &m->toolbartable[index];

	int offsetX = item->indexX;
	
	uint32_t tint = color;
	if (index == m->selectedbutton) {
		tint = selectedColor;
	}

	PlaceFromAtlas(m, m->toolbarData, offsetX, 0, locationX, 6, m->iconSize, m->iconSize, tint, 1.0f);

	if (item->isSeperator) {
		int location = locationX + (m->iconSize)+4;
		dDrawRectangle(m, location, 12, 1, m->toolheight-25, 0x4DFFFFFF, 0.3);
	}
}

void RenderFullscreenIcon(GlobalParams* m, bool aeromode){
	UpdateMousePos(m);
	if(m->width <= 535) return;

	// actually draw the fullscreen icon
	PlaceFromAtlas(m, m->fullscreenIconData, 0, 0, m->width-30, 18, 12, 11, 0xFFFFFFFF, 0.6f);
	
}

void RenderToolbarContainer(GlobalParams* m) {

	// First the blur
	if (m->CoordTop <= (m->toolheight*m->uiscale)) {
    	gaussian_blur(m, m->width, m->toolheight, 4.0f, 0, 0);
		dDrawFilledRectangle(m, 0, 1, m->width, m->toolheight-1, 0xFF0C0C0C, 0.65f);
	} else {
		dDrawFilledRectangle(m, 0, 1, m->width, m->toolheight-1, 0xFF100F0F, 1.0f);
	}
	
	// the background

	// The three border lines
	drawLine(m, 0, 0, m->width, true, 0xFF333333, 1.0f);
	drawLine(m, 0, m->toolheight-4, m->width, true, 0xFFFF0000, 0.2f);
	drawLine(m, 0, m->toolheight-2, m->width, true, 0xFFFFFFFF, 0.3f);
	drawLine(m, 0, m->toolheight-1, m->width, true, 0xFF000000, 1.0f);
}

void RenderToolbarContainerAero(GlobalParams* m) {
	// make clear
	glEnable(GL_SCISSOR_TEST);
	glScissor(0, m->height - m->toolheight, m->width, m->toolheight);
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glClear(GL_COLOR_BUFFER_BIT);
	glDisable(GL_SCISSOR_TEST);
}

void RenderToolbarIcons(GlobalParams* m, uint32_t color, uint32_t selectedColor) {
	// GetLocationFromButton, RenderToolbarButtons, getXbuttonID
	// Make sure they are all synced

	int p = m->starttoolbarloc;
	for (size_t i = 0; i < m->toolbartable.size(); i++) {
		RenderToolbarIcon(m, i, p+2, color, selectedColor);
		
		p += GetIndividualButtonPush(m, i);
		if (m->imgwidth < 1) {
			return;
		}
		if (m->drawmode && i == 11) {
			return;
		}
	}
}

void RenderToolbarButtons(GlobalParams* m, bool aeromode){
	// BUTTONS 
	if (!m->toolbarData.valid) return;
	
	//-- The border when selecting annotate
	if (m->drawmode) {
		// 7 means draw
		dDrawDoubleBorder(m, GetLocationFromButton(m, 7)-1, 3, m->iconSize+4 + 2, m->toolheight - 6, 0xFF000000, 1.0f);
	}
	
	RenderToolbarIcons(m, 0xC0FFFFFF, 0xC0FFE0E0);

	if (m->selectedbutton >= 0 && m->selectedbutton < m->toolbartable.size()) {
		int in = m->selectedbutton;

		// hover fill
		dDrawRoundedFilledRectangle(m, GetLocationFromButton(m, in)-1, 3, m->iconSize+4+2, m->toolheight - 6, 0xFFFF8080, 0.3f);
		
		// hover border
		dDrawDoubleBorder(m, GetLocationFromButton(m, in)-1, 3, m->iconSize+4 +2, m->toolheight - 6, 0xFF000000, 1.0f);
		
		dDrawRoundedRectangle(m, GetLocationFromButton(m, in)+2, 6, m->iconSize, m->toolheight - 12, 0xFFFF0000, 0.2f);
	}
}

int chkstr = 0;

void DrawVersion(GlobalParams* m, bool aeromode) {
	// version
	SwitchFont(m->OCRAExt);
	int yloc = 15;

	if(m->width <= 540) {
		yloc = m->toolheight + 4;
	}

	std::string str = REAL_BIG_VERSION;
	uint32_t vcolor = m->aeromode ? 0xFFFFFFFFFF : 0xFFFFb0b0b0;
	if(str.find('*') != std::string::npos) {
		vcolor = 0xFFFF8080;
	}
	
	if(aeromode) {
		PlaceString(m, 13, str.c_str(), m->width - 71, yloc, vcolor);
	} else {
		PlaceString(m, 13, str.c_str(), m->width - 71, yloc, vcolor);
	}	

	if(chkstr == 0) {
    	const char* renderer = (const char*)glGetString(GL_RENDERER);
		
    	if (renderer != nullptr && strstr(renderer, "GDI Generic") != nullptr) {
			chkstr = 2;
    	} else {
			chkstr = 1;
		}
	}

	if(chkstr == 2) {
		SwitchFont(m->Verdana);
		PlaceString(m, 14, "No GPU Hardware Detected. Running in safe mode", 10, m->height-24, 0x20FFFFFF);
	}
	
}

void RenderToolbar(GlobalParams* m, bool aeromode) {


	int lcd = m->lcd;
	if(aeromode) m->lcd = false;

	
	if(aeromode) {
		RenderToolbarContainerAero(m);
	} else {
		RenderToolbarContainer(m);
	}

	DrawVersion(m, aeromode);
	RenderFullscreenIcon(m, aeromode);

	RenderToolbarButtons(m, aeromode);

	if(aeromode) m->lcd = lcd;

	
}

void RenderToolbarTooltips(GlobalParams* m) {
	// tooltips
	
	// fullscreen icon coordinates
	bool nearf = ((m->mpos.x > m->width - 36 && m->mpos.x < m->width - 13) && (m->mpos.y > 12 && m->mpos.y < 33));

	bool exclude = (m->selectedbutton < 0 || m->selectedbutton >= m->toolbartable.size() || m->isMenuState);
	if (exclude && !nearf) {
		return;
	}

	int in = m->selectedbutton;
	int loc;
	std::string txt = "Error";
	

	if(nearf) {
		dDrawRoundedFilledRectangle(m, m->width-37, 11, 26, 25, 0xFFFF8080, 0.3f);
		dDrawDoubleBorder(m, m->width-37, 11, 26, 25, 0xFF000000, 1.0f);
		dDrawRoundedRectangle(m, m->width-34, 14, 20, 19, 0xFFFF0000, 0.2f);
		loc = m->width-150;
		txt = "Fullscreen (F11)";
		if(m->fullscreen) {
			txt = "Exit Fullscreen (F11)";
			loc = m->width - 190;
		}
	} else {
		loc = 1 + (GetLocationFromButton(m, in));
		if (m->selectedbutton < m->toolbartable.size()) {
			txt = m->toolbartable[m->selectedbutton].name;
		}
	}

	if(in == 7 && m->drawmode) {
		int off = -20;
		uint32_t shiftx = loc+2;
		SwitchFont(m->Verdana);

		uint32_t dcolor = 0xFFC0C0C0;
		PlaceString(m, 12, "Annotate Shortcuts", shiftx, m->toolheight + 28+off, dcolor);
		SwitchFont(m->OCRAExt);

		PlaceString(m, 10, "Draw        Left Mouse", shiftx, m->toolheight + 43+off, dcolor);
		PlaceString(m, 10, "Pan         Middle Mouse", shiftx, m->toolheight + 53+off, dcolor);
		PlaceString(m, 10, "Erase       Ctrl", shiftx, m->toolheight + 63+off, dcolor);
		PlaceString(m, 10, "Transparent Ctrl+Shift", shiftx, m->toolheight + 73+off, dcolor);
		PlaceString(m, 10, "Eyedropper  Shift+Z", shiftx, m->toolheight + 83+off, dcolor);
		return;
	}

	// actual tooltips
	gaussian_blur(m, (txt.length() * 8) + 12, 20, 4.0f, loc-1, m->toolheight+4);

	dDrawRoundedFilledRectangle(m, loc-2, m->toolheight + 3, (txt.length() * 8) + 14, 22, 0xFF000000, 0.5f);
	dDrawDoubleBorder(m, loc - 2, m->toolheight + 3, (txt.length() * 8) + 14, 22, 0xFF000000,1.0f);

	SwitchFont(m->OCRAExt);
	PlaceStringShadow(m, 14, txt.c_str(), loc + 3, m->toolheight + 4, 0xFFFFFFFF);

}

void DrawMenuIcon(GlobalParams* m, int locationX, int locationY, int atlasX, int atlasY, int opacity2) {
	PlaceFromAtlas(m, m->menu_icon_atlas, atlasX, atlasY, locationX, locationY, 12, 12, 0xFFFFFFFF, opacity2/255.0f);
}

// rendermenu, placemenu
void DrawMenu(GlobalParams* m) { // render menu draw menu
	UpdateMousePos(m);

	int mH = m->mH;
	int miX = 175;
	int miY = (m->menuVector.size() * mH) + m->menuVector.size();

	m->menuSX = miX;
	m->menuSY = miY - 2; // FIX-Crash when on border

	int posX = (m->menuX > (m->width - m->menuSX)) ? (m->width - m->menuSX) : m->menuX;
	int posY = (m->menuY > (m->height - m->menuSY)) ? (m->height - m->menuSY) : m->menuY;

	m->actmenuX = posX;
	m->actmenuY = posY;

	gaussian_blur(m, miX-2, miY-2, 4.0f, posX+1, posY+1);
	// container
	DrawMenuShadow(posX + 2.0f, posY + 2.0f, miX, miY, 6.0f, 16.0f, 0.55f);
	dDrawRoundedFilledRectangle(m, posX, posY, miX, miY, 0xFF000000, 0.45f);
	dDrawDoubleBorder(m, posX, posY, miX, miY, 0xFF000000, 1.0f);
	dDrawRoundedRectangle(m, posX+3, posY+3, miX-6, miY-6, 0xFFFF0000, 0.2f);


	// mpos: mp

	int selected = m->menuselected;
	if (selected < m->menuVector.size() && IfInMenu(m->mpos, m) && *(m->menuVector[selected].enable_condition) && selected >= 0 ) {
		int hoverLocX = posX + 4;
		int hoverLocY = posY + 4 + ((mH)*selected);
		int hoverSizeX = miX - 8;
		int hoverSizeY = mH - 3;

		// This is for hovering over your favorite menu button
		dDrawRoundedFilledRectangle(m, hoverLocX-1, hoverLocY-1, hoverSizeX+2, hoverSizeY+2, 0xFFFF8080, 0.3f);   // FILL
		dDrawDoubleBorder(m, hoverLocX - 1, hoverLocY - 1, hoverSizeX + 2, hoverSizeY + 2, 0xFF000000, 1.0f);
		dDrawRoundedRectangle(m, hoverLocX+2, hoverLocY+2, hoverSizeX-4, hoverSizeY-4, 0xFFFF0000, 0.2f);
	}
	
	SwitchFont(m->Verdana);
	for (int i = 0; i < m->menuVector.size(); i++) {
		bool enabled = *(m->menuVector[i].enable_condition);
		
		std::string mystr = m->menuVector[i].name;
		if (mystr.length() >= 3 && mystr.substr(mystr.length() - 3) == "{s}") {
			mystr = mystr.substr(0, mystr.length() - 3);
		}


		int opacity = 255;
		if(!enabled) {
			opacity = 128;
			PlaceString(m, 12, mystr.c_str(), posX + 26, (mH * i) + posY + 9, 0xFF808080);
		} else {
			PlaceStringShadow(m, 12, mystr.c_str(), posX + 26, (mH * i) + posY + 9, 0xFFF0F0F0);
		}
		
		DrawMenuIcon(m, posX + 10, (mH* i) + posY + 10, m->menuVector[i].atlasX, m->menuVector[i].atlasY, opacity);
												// changed when adding icon
		
		if (i == m->menuVector.size()-1) continue;

		if (strstr(m->menuVector[i].name.c_str(), "{s}")) { // seperator
			dDrawFilledRectangle(m, posX + 8, posY + mH + (mH * i) + 2, miX - 16, 1, 0xFFFFFFFF, 0.25f);
		}
	}
}

void RenderSlider(GlobalParams* m, Slider slider, POINT mPP, float position) {
	float highlightOpacity = 0.3f;

	if (IsInSlider(slider)) {
		
		highlightOpacity = 0.45f;
		if(m->Leftdown) {
			highlightOpacity = 0.75f;
		}
	}

	int offsetX = (*slider.parentX)+slider.x;
	int offsetY = (*slider.parentY)+slider.y;
	int sizex = slider.endX - slider.x;
	int sizey = slider.endY - slider.y;
	
	dDrawDoubleBorder(m, offsetX+ 0, offsetY+sizey/2-3, sizex+2, 7, 0xE6000000, 0.9f, highlightOpacity); // slider
	
	dDrawRoundedRectangle(m, offsetX+2, offsetY+sizey/2-1, sizex-2, 3, 0xFF000000, 0.5f);

	drawLine(m, offsetX+4, offsetY+sizey/2, sizex-6, true, 0xFFFFFFFF, 0.15f);

	int pos = ((sizex) * position) + offsetX-2;
	dDrawDoubleBorder(m, pos, offsetY, 6, sizey, 0xFF000000, 1.0f, 0.5f); // knob
}

void DrawBottomFakeToolbar(GlobalParams* m) {

    gaussian_blur(m, m->width, m->toolheight, 4.0f, 0, m->height-m->toolheight);

	dDrawFilledRectangle(m, 0, m->height-m->toolheight+2, m->width, m->toolheight-2, 0xFF050505, 0.65f);
	dDrawFilledRectangle(m, 0, m->height-m->toolheight+2, m->width, 1, 0xFFFFFFFF, 0.2f);
	dDrawFilledRectangle(m, 0, m->height-m->toolheight+1, m->width, 1, 0xFF000000, 1.0f);
}

void DrawDrawModeMenu(GlobalParams* m){
	UpdateMousePos(m);
	bool aeromode = m->aeromode && (!m->fullscreen);
	int lcd = m->lcd;
	if(aeromode) m->lcd = false;

	uint32_t textc = 0xFFFFFFFF;
	//if (m->width < 620) { return; }
	SwitchFont(m->SegoeUI);
	m->drawMenuOffsetX = 434; // CHANGED WHEN ADDING SEPERATORS  // -------changed when added copy----- // changed when padded icon less // changed when squishing a little
	m->drawMenuOffsetY = 0;

	int sizeCx = m->width-m->drawMenuOffsetX - 77; // offset
	if (sizeCx < 480) { // changed when added copy +31 // changed when adding hard/soft // changed when squishing a little
		m->drawMenuOffsetX = 0;
		m->drawMenuOffsetY = m->height - 41;
		sizeCx = m->width;
		
		// bottom toolbar
		DrawBottomFakeToolbar(m);
	}
	
	// draw main
	dDrawRoundedFilledRectangle(m, m->drawMenuOffsetX, m->drawMenuOffsetY+1, sizeCx, 40, 0x800B0B0B, 0.5f);

	// draw outline
	dDrawDoubleBorder(m, m->drawMenuOffsetX, m->drawMenuOffsetY+1, sizeCx, 40, 0x80000000, 0.5f);


	dDrawRoundedRectangle(m, m->drawMenuOffsetX+3, m->drawMenuOffsetY+4, sizeCx-6, 34, 0xFFFF0000, 0.2f);

	// draw seperator
	dDrawFilledRectangle(m, m->drawMenuOffsetX+75, m->drawMenuOffsetY + 15, 1, 17, 0x4DFFFFFF, 0.3f);
	dDrawFilledRectangle(m, m->drawMenuOffsetX + 254, m->drawMenuOffsetY + 15, 1, 17, 0x4DFFFFFF, 0.3f);

	if(aeromode) {
		PlaceStringShadow(m, 14, "Color", m->drawMenuOffsetX +11, m->drawMenuOffsetY + 13, textc);
		PlaceStringShadow(m, 14, "Size", m->drawMenuOffsetX +83, m->drawMenuOffsetY + 13, textc);
		PlaceStringShadow(m, 14, "Opacity", m->drawMenuOffsetX +264, m->drawMenuOffsetY + 13, textc);
	} else {
		PlaceString(m, 14, "Color", m->drawMenuOffsetX +11, m->drawMenuOffsetY + 13, textc);
		PlaceString(m, 14, "Size", m->drawMenuOffsetX +83, m->drawMenuOffsetY + 13, textc);
		PlaceString(m, 14, "Opacity", m->drawMenuOffsetX +264, m->drawMenuOffsetY + 13, textc);
	}

	std::string drawstr = std::to_string((int)std::round(m->drawSize));

	int off = 235;
	if(m->drawSize>9.5f) {
		off = 230;
	}
	if(m->drawSize>99.5f) {
		off = 225;
	}

	if(aeromode) {
		PlaceStringShadow(m, 14, drawstr.c_str(), m->drawMenuOffsetX + off, m->drawMenuOffsetY + 13, textc);
	} else {
		PlaceString(m, 14, drawstr.c_str(), m->drawMenuOffsetX + off, m->drawMenuOffsetY + 13, textc);
	}

	char str2[256];
	sprintf(str2, "%d%%", (int)round(m->a_opacity*100.0f));
	if(aeromode) {
		PlaceStringShadow(m, 14, str2, m->drawMenuOffsetX + 414, m->drawMenuOffsetY + 13, textc);
	} else {
		PlaceString(m, 14, str2, m->drawMenuOffsetX + 414, m->drawMenuOffsetY + 13, textc);
	}
	PlaceString(m, 14, str2, m->drawMenuOffsetX + 414, m->drawMenuOffsetY + 13, textc);

	// draw color square
	dDrawRoundedFilledRectangle(m, m->drawMenuOffsetX + 50, m->drawMenuOffsetY + 13, 20, 20, m->a_drawColor, true); // actual color
	dDrawDoubleBorder(m, m->drawMenuOffsetX +50, m->drawMenuOffsetY + 13, 20, 20, 0xE6000000, 0.9f);
	
	// draw hard/soft area h/s
	dDrawDoubleBorder(m, m->drawMenuOffsetX + 460, m->drawMenuOffsetY + 13, 20, 20, 0xE6000000, 0.9f);

	std::string let = "H";
	if (m->a_softmode) {
		let = "S";
	}
	
	if(aeromode) {
		PlaceString(m, 14, let.c_str(), m->drawMenuOffsetX + 465, m->drawMenuOffsetY + 14, 0xFFC0C0C0);
	} else {
		PlaceString(m, 14, let.c_str(), m->drawMenuOffsetX + 465, m->drawMenuOffsetY + 14, 0xFF808080);
	}


	float sizeLeveler = sqrt(m->drawSize-1) / sqrt(m->imgheight-1); // I used ALGEBRA!
	if (sizeLeveler > 1.0f) { sizeLeveler = 1.0f; }
	if (sizeLeveler < 0.0f) { sizeLeveler = 0.0f; }

	float opacitylever = m->a_opacity;

	// mpos: mp

	RenderSlider(m, m->brush_size_slider, m->mpos, sizeLeveler);
	RenderSlider(m, m->brush_opacity_slider, m->mpos, opacitylever);

	if(aeromode) m->lcd = lcd;
}

void RenderCropGUI(GlobalParams* m) {
	// crop UI

	dDrawFilledRectangle(m, 0, 0, m->width, m->height, 0xFF000000, 0.7f);

	SwitchFont(m->OCRAExt);
	PlaceString(m, 14, "Move handles with mouse then right click to confirm changes", 10, 10, 0xFFFFFFFF);

	uint32_t distLeft, distRight, distTop, distBottom;
	GetCropCoordinates(m, &distLeft, &distRight, &distTop, &distBottom);
	distLeft/=m->uiscale; distRight/=m->uiscale; distTop/=m->uiscale; distBottom/= m->uiscale;

	uint32_t c = 0xFFFFFFFF; uint32_t sc = 0xFFFF8080;

	PlaceFromAtlas(m, m->cropImageData, 0, 0, distLeft, distTop, 16, 16, m->CropHandleSelectTL ? sc : c, 1.0f);
	PlaceFromAtlas(m, m->cropImageData, 16, 0, distRight-16, distTop, 16, 16, m->CropHandleSelectTR ? sc : c, 1.0f);
	PlaceFromAtlas(m, m->cropImageData, 0, 16, distLeft, distBottom-16, 16, 16, m->CropHandleSelectBL ? sc : c, 1.0f);
	PlaceFromAtlas(m, m->cropImageData, 16, 16, distRight-16, distBottom-16, 16, 16, m->CropHandleSelectBR ? sc : c, 1.0f);

	int widthOfImage = m->imgwidth * m->mscaler;
	int heightOfImage = m->imgheight * m->mscaler;

	dDrawRectangle(m, distLeft, distTop, distRight-distLeft, distBottom-distTop, 0xFFFFFFFF, 1.0f);
}

void DrawAnnotationCircle(GlobalParams* m, POINT p){
	float actdrawsize = m->drawSize;
	if(m->drawtype == 0 && m->drawSize > 1.5f)
		actdrawsize *= 2.0f;
	if(actdrawsize <= 0) {
		return;
	}
	if(IsInImage(p, m) && (!IfInMenu(p, m) || !m->isMenuState) ) {
			int k = (int)((float)(p.x - m->CoordLeft) * (1.0f / m->mscaler));
			int v = (int)((float)(p.y - m->CoordTop) * (1.0f / m->mscaler));

			int realx = (float)m->CoordLeft + (((float)k+0.5f) * m->mscaler+0.5f);
			int realy = (float)m->CoordTop + (((float)v+0.5f) * m->mscaler);

			float dia = (actdrawsize * m->mscaler)-2;
			if(dia > 4.0f) {
				CircleGenerator(m, dia, realx, realy, 0xFF808080, CanRenderToolbarMacro);
		}
	}
}

void RenderDrawModeGuide(GlobalParams* m){
	UpdateMousePos(m);
	SwitchFont(m->SegoeUI);

	uint32_t x = m->dmguide_x;
	uint32_t y = m->dmguide_y;
	uint32_t sx = m->dmguide_sx;
	uint32_t sy = m->dmguide_sy;

	gaussian_blur(m, sx-2, sy-2, 4.0f, x+1, y+1);
	
	dDrawRoundedFilledRectangle(m, x, y, sx, sy, 0xFF000000, 0.4f);
	dDrawDoubleBorder(m, x, y, sx, sy, 0xFF000000, 0.8f);

	int ilocx = 5;
	int ilocy = 47;

	PlaceFromAtlas(m, m->dmguideIconData, 0, 0, ilocx, ilocy, 41, 164, 0xFFFFFFFF, 1.0f);

	// not hover, but selected

	if ((GetKeyState(VK_CONTROL) & 0xFF8000 && GetKeyState(VK_SHIFT) & 0xFF8000) || m->drawtype == 3) {
		// transparent
		dDrawDoubleBorder(m, ilocx+2, ilocy+84, 37, 37, 0xFF000000, 0.8f);
	}
	else if (GetKeyState(VK_CONTROL) & 0xFF8000 || m->Rightdown || (m->drawtype == 0)) {
		// erase
		dDrawDoubleBorder(m, ilocx+2, ilocy+43, 37, 37, 0xFF000000, 0.8f);
	} else {
		// pen
		dDrawDoubleBorder(m, ilocx+2, ilocy+2, 37, 37,0xFF000000, 0.8f);
	}

	if(m->eyedroppermode) {
		dDrawDoubleBorder(m, ilocx+2, ilocy+125, 37, 37, 0xFF000000, 0.8f);
	}

	// mpos: mPp

	int offsets[] = {2, 43, 84, 125};
	std::string txts[] = {"Draw", "Erase", "Transparent", "Eyedropper"};

	if(m->dmguidebutton >= 0) {

		
		dDrawRoundedFilledRectangle(m, ilocx+2, ilocy+offsets[m->dmguidebutton], 37, 37, 0xFFFF8080, 0.3f);
		dDrawDoubleBorder(m, ilocx+2, ilocy+offsets[m->dmguidebutton], 37, 37, 0xFF000000, 1.0f);
		dDrawRoundedRectangle(m, ilocx+5, ilocy+offsets[m->dmguidebutton]+3, 31, 31, 0xFFFF0000, 0.2f);

		// tooltip

		uint32_t loc = 60;
		uint32_t yloc = offsets[m->dmguidebutton]+8;
			
		std::string txt = txts[m->dmguidebutton];
		gaussian_blur(m, (txt.length() * 8) + 12, 20, 4.0f, loc-1, m->toolheight+4+yloc);
		
		dDrawRoundedFilledRectangle(m, loc-2, m->toolheight + 3+yloc, (txt.length() * 8) + 14, 20, 0xFF000000, 0.4f);
		dDrawDoubleBorder(m, loc - 2, m->toolheight + 3+yloc, (txt.length() * 8) + 14, 22, 0xFF000000, 0.8f);

		SwitchFont(m->OCRAExt);
		PlaceStringShadow(m, 14, txt.c_str(), loc + 3, m->toolheight + 4+yloc, 0xFFFFFFFF);
		
	}
}

bool last_render_toolbar = false;

void DrawGUI(GlobalParams* m) {
	UpdateMousePos(m);
	// Initialize the GUI Renderer
	InitializeRenderOperations(m);

	// mpos: p

	ResetCoordinates(m);

	// update menu conditions
	m->undo_menucondition = m->undoStep > 0;
	m->redo_menucondition = (m->undoStep) < ((int)m->undoData.size() - 1); // got from RedoBus

	m->isimage_menucondition = (m->imgwidth>0 && m->imgheight>0 && m->imgdata);

	if (m->drawmode) {
		RenderDrawModeGuide(m);
	}

	// toolbar rendering code

	bool toolbar = CanRenderToolbarMacro;

	if((toolbar != last_render_toolbar) && m->aeromode) {
		// changed
		if(CanRenderToolbarMacro && (!m->fullscreen)) {
			DwmExtend(m->hwnd, m->toolheight);
		} else {
			DwmExtend(m->hwnd, 0);
		}
	}
	
	last_render_toolbar = toolbar && (!m->fullscreen);
	
	if ((toolbar)) {
		RenderToolbar(m, m->aeromode && (!m->fullscreen));
	}

	if (toolbar) {
		RenderToolbarTooltips(m);
	}

	if (m->drawmode && (((!m->fullscreen && m->height >= 250) || m->mpos.y < m->toolheight) || m->drawMenuOffsetY > 1)) {
		DrawDrawModeMenu(m);
	}

	if (m->isInCropMode) {
		RenderCropGUI(m);
	}

	if (m->isMenuState) {
		DrawMenu(m);
	}

	// draw annotation circle
	
	if (m->drawmode && m->mscaler > 0 && !m->eyedroppermode) {
		DrawAnnotationCircle(m, m->mrawpos);
	}

	if (m->loading) {
		SwitchFont(m->SegoeUI);
		PlaceStringShadow(m, 20, "Loading", 10, m->toolheight + 10, 0xFFFFFFFF);
	}

	if (m->deletingtemporaryfiles) {
		SwitchFont(m->OCRAExt);
		PlaceString(m, 30, "-- Maintenance --", 33, 50, 0xFFFFFFFF);
		PlaceString(m, 50, "Deleting temporary files", 33, 100, 0xFFFFFFFF);
	}

	// move indicator for draw text
	if(m->drawtext_access_dialog_hwnd) {
		// from image to screen
		int k =  m->mscaler*std::clamp(m->locationXtextvar, 0, m->imgwidth)+m->CoordLeft;
		int v = m->mscaler*std::clamp(m->locationYtextvar, 0, m->imgheight)+m->CoordTop;
		DrawMenuIcon(m, (k/m->uiscale)-5, (v/m->uiscale)-5, 1, 27, 255);
	}

	// debug mode
	SwitchFont(m->SegoeUI);
	if (m->debugmode) {
		char debug[256];
		sprintf(debug, "WASDX: %f: MSDT: %f: RES: %f: Undo Queue: %d:Undo Step: %d: LD: %d | RD: %d | ", m->wasdX, m->ms_time+m->dt_time, m->a_resolution, m->ProcessOfMakingUndoStep, m->undoStep, m->Leftdown, m->Rightdown);
		PlaceString(m, 16, debug, 12, m->toolheight + 8, 0xFF808080);

		uint32_t color = (m->debug_integer%4 > 2) ? 0xFFFFFF00 : ((m->debug_integer%4 > 1) ? (0xFF0000FF) : ( (m->debug_integer%4 > 0) ? 0xFF00FF00 : 0xFFFF0000 ));
		dDrawFilledRectangle(m, 50, 150, 100, 100, color, 0.5f);
	}

	if(m->draw_updates_debug) {
		uint32_t testc = 0xFFFF00FF;
		if(rand()%2==0) {
			testc = 0xFF00FF00;
		}
		dDrawFilledRectangle(m, 0, 0, m->width, m->height, testc, 0.5f);
	}

	// Update window title
	std::string aststring = "";
	if (m->shouldSaveShutdown) {
		aststring = "*";
	}

	std::string titlebar_string = m->name_full;
	if(!m->fpath.empty()) {
		titlebar_string += " | " + m->fpath + aststring + " | " + std::to_string((int)(m->mscaler * 100.0f)) + "%";
	}
	if(m->drawmode) {
		titlebar_string += " (Annotate)";
	}
	SetWindowText(m->hwnd, titlebar_string.c_str());

	DeInitializeRenderOperations();
}