#include "headers/imgload.hpp"
#include "headers/globalvar.hpp"
#include "vendor/stb_image.h"
#include "vendor/stb_image_write.h"
#include "headers/leftrightlogic.hpp"
#include "headers/ops.hpp"
#include <shlobj.h>
#include <cctype>

bool CheckIfStandardFile(const char* filepath) {
	return (isFile(filepath, ".jpeg") || isFile(filepath, ".jpg") || isFile(filepath, ".png") ||
		isFile(filepath, ".tga") || isFile(filepath, ".bmp") || isFile(filepath, ".psd") ||
		isFile(filepath, ".gif") || isFile(filepath, ".hdr") || isFile(filepath, ".pic")
		|| isFile(filepath, ".pmn"));
}

struct BitmapReturn {
	bool success;
	std::string error;
	int width;
	int height;
	void* data;
};

BitmapReturn SnapBitmapFromFile(GlobalParams* m, const char* standardPath) {

	void* data;

	int channels;

	if(CheckIfStandardFile(standardPath)){
		int w, h;
		data = stbi_load(standardPath, &w, &h, &channels, 4);
		
		if (!data) {
			std::string er = "Error loading image data " + std::string(standardPath);
			return {0, er, 0, 0, 0};
		}
		InvertAllColorChannels((uint32_t*)data, w, h);
		return {1, "", w, h, data};
	}

	if (isFile(standardPath, ".sfbb")) {
		int w, h;
		data = decodesfbb(standardPath, &w, &h);

		if (!data) {
			return {0, "Error loading SFBB image data", 0, 0, 0};
		}
		return {1, "", w, h, data};
	}
	else if(isFile(standardPath, ".ico")) {
		int w, h;
		data = decodeico(standardPath, &w, &h);
		if(!data) {
			return {0, "Error loading ICO image data", 0, 0, 0};
		}
		return {1, "", w, h, data};
	}
	else if (isFile(standardPath, ".svg")) {
		int w, h;

				#ifdef _SVG
		data = decodesvg(standardPath, &w, &h);
		
		if (!data) {
			return {0, "Error loading SVG image data", 0, 0, 0};
		}
		
		return {1, "", w, h, data};
				#else
		return {0, "SVG Support is disabled on this build", 0, 0, 0};
				#endif


	}
	else if (isFile(standardPath, ".m45")) {
		int w, h;
		data = decode_m45(standardPath, &w, &h);

		if (!data) {
			return {0, "Error loading M45 image data", 0, 0, 0};
		}

		InvertAllColorChannels((uint32_t*)data, w, h);
		return {1, "", w, h, data};
	}
	else if (isFile(standardPath, ".irbo")) {
		int w, h;
		data = decodeirbo(standardPath, &w, &h);

		if (!data) {
			return {0, "Error loading IRBO image data", 0, 0, 0};
		}

		InvertAllColorChannels((uint32_t*)data, w, h);
		
		return {1, "", w, h, data};
	}
	return {0, "File is in an unrecognized format", 0, 0, 0};
}



#include <filesystem>
std::string OpenFileSaveDialog(GlobalParams* m, HWND hwnd) {
	OPENFILENAME ofn;
	char szFileName[200];

	SYSTEMTIME systemTime;
	GetLocalTime(&systemTime);

	sprintf(szFileName, "IMG_saved %04d-%02d-%02d %02d%02d%02d",
		systemTime.wYear, systemTime.wMonth, systemTime.wDay,
		systemTime.wHour%24, systemTime.wMinute, systemTime.wSecond);

	ZeroMemory(&ofn, sizeof(OPENFILENAME));
	std::filesystem::path p = std::filesystem::path(m->fpath);
	std::string ppath = p.parent_path().string();
	const char* pa = ppath.c_str();
	ofn.lpstrInitialDir = pa;
	ofn.lStructSize = sizeof(OPENFILENAME);
	ofn.hwndOwner = NULL;
	ofn.lpstrFilter = "PNG File (*.png)\0*.png\0BMP File (*.bmp)\0*.bmp\0TGA File (*.tga)\0*.tga\0JPEG File (*.jpg;*.jpeg)\0*.jpg;*.jpeg\0ICO File (*.ico)\0*.ico\0SFBB File (*.sfbb)\0*.sfbb\0M45 File (*.m45)\0*.m45\0IRBO File (*.irbo)\0*.irbo\0All Files (*.*)\0*.*\0";
	ofn.lpstrFile = szFileName;
	ofn.nMaxFile = sizeof(szFileName);
	ofn.nMaxFile = MAX_PATH;
	ofn.lpstrDefExt = "png";
	ofn.lpstrTitle = "Save Image | Warning: This will apply any draft annotations";
	ofn.Flags = OFN_OVERWRITEPROMPT;

	if (GetSaveFileName(&ofn)) {
		std::string selectedPath = ofn.lpstrFile;
		return selectedPath;
	}
	return "Invalid";
}

bool ActuallySaveImage(GlobalParams* m, std::string res){

	std::filesystem::path f(res);
	if(f.empty()) {
		MessageBox(0, "Can not find file path", "Failed to save image", MB_OK | MB_ICONERROR);
		return false;
	}
	if(f.extension().empty()) {
		MessageBox(0, "Can not find file path extension", "Failed to save image", MB_OK | MB_ICONERROR);
		return false;
	}

	std::string ext = f.extension().string();

	TurnOnLoad(m);

	InvertAllColorChannels((uint32_t*)m->imgdata, m->imgwidth, m->imgheight);
	int yes = 0;
	std::string failstring = "Failed to save image due to an error with the saving process " + res + " :Extension: " + ext;
	if(ext == ".png") {
		yes = stbi_write_png(res.c_str(), m->imgwidth, m->imgheight, 4, m->imgdata, 0);
	} else if (ext == ".bmp") {
		yes = stbi_write_bmp(res.c_str(), m->imgwidth, m->imgheight, 4, m->imgdata);
	} else if (ext == ".tga") {
		yes = stbi_write_tga(res.c_str(), m->imgwidth, m->imgheight, 4, m->imgdata);
	} else if (ext == ".jpg" || ext == ".jpeg") {
		yes = stbi_write_jpg(res.c_str(), m->imgwidth, m->imgheight, 4, m->imgdata, 85);
	} else if(ext == ".sfbb") {
		const char* fs = encodesfbb(res.c_str(), m->imgdata, m->imgwidth, m->imgheight, 4);
		yes = strcmp(fs, "success") == 0;
		if(!yes) {failstring = std::string(fs);}
	} else if(ext == ".m45") {
		yes = encodedata(m->imgdata, m->imgwidth, m->imgheight, res.c_str());
	} else if(ext == ".irbo") {
		const char* fs = encodeirbo(res.c_str(), m->imgdata, m->imgwidth, m->imgheight, 4);
		yes = strcmp(fs, "success") == 0;
		if(!yes) {failstring = std::string(fs);}
	} else {
		yes = 0;
		failstring = "Failed to save image due to insufficient format: " + res + " :Extension: " + ext;
	}

	InvertAllColorChannels((uint32_t*)m->imgdata, m->imgwidth, m->imgheight);

	if(!yes) {
		MessageBox(0, failstring.c_str(), "Failed to save image", MB_OK | MB_ICONERROR);
		TurnOffLoad(m);
		return false;
	}

	m->shouldSaveShutdown = false;
	OpenImageFromPath(m, res, false);

	// loading should be turned off here, but do it anyway
	TurnOffLoad(m);
	return true;
}

bool PrepareSaveImage(GlobalParams* m) {
	std::string res = OpenFileSaveDialog(m, m->hwnd);

	if (res != "Invalid") {
		ActuallySaveImage(m, res);
		return true;
	} else {
		return false;
	}
}

// the bool is whether or not we should continue or not
bool doIFSave(GlobalParams* m) {
	if (m->shouldSaveShutdown == true) {
		SetForegroundWindow(m->hwnd);
		int msgboxID = MessageBox(m->hwnd, "Would you like to save changes to the image", "Are you sure?", MB_YESNOCANCEL | MB_ICONQUESTION);
		if (msgboxID == IDYES) {
			bool isactually = PrepareSaveImage(m);
			return isactually;
		}
		else if (msgboxID == IDNO) {
			// do it anyway
			return true; // yes, continue
		}
		else {
			return false; // no, don't continue
		}
	}
	return true;
}


bool AllocateBlankImage(GlobalParams* m, uint32_t color) {

	
	int bimgw = 1280;
	int bimgh = 720;

    if(!CheckOpenGLCompat(m, bimgw, bimgh)) {
		bimgw = 64;
		bimgh = 64;
		MessageBox(0, "The image has been resized to 64x64 pixels for now", "Notice", MB_OK);
    }

	if (!doIFSave(m)) {
		TurnOffLoad(m);
		return false;
	}

	// remember when I drew with the small brush and when I clicked blank it cleared the undo. yeah, the order, I switched it
	m->undoData.clear();
	m->undoStep = 0;
	m->drawmode = false;
	TurnOffDraw(m);

	clear_kvector();

	TurnOnLoad(m);

	m->fpath = "Untitled";

	if (m->imgdata) {
		FreeData(m->imgdata);
	}
	if (m->imgoriginaldata) {
		FreeData(m->imgoriginaldata);
	}

	// put thing here

	
	m->imgwidth = bimgw;
	m->imgheight = bimgh;
	m->imgdata = vismalloc(bimgw * bimgh *4, "Blank Image: New Image");
	m->imgoriginaldata = vismalloc(bimgw * bimgh *4, "Blank Image: New Original Image");
	for (int y = 0; y < bimgh; y++) {
		for (int x = 0; x < bimgw; x++) {
			*GetMemoryLocation(m->imgdata, x, y, bimgw, bimgh) = color;
			*GetMemoryLocation(m->imgoriginaldata, x, y, bimgw, bimgh) = color;
		}
	}

	// Auto-zoom
	autozoom(m);
	m->shouldSaveShutdown = false;

	TurnOffLoad(m);

	return true;
}

/*
Just a reference: real struct in header
enum LoadImageResult {
	LI_NotReady,
	LI_Failed,
	LI_Success
};*/

// openimagefrompath function here
LoadImageResult OpenImageFromPath(GlobalParams* m, std::string kpath, bool isLeftRight) {

	if (!doIFSave(m)) {
		TurnOffLoad(m);
		return LI_NotReady;
	}

	BitmapReturn image = SnapBitmapFromFile(m, kpath.c_str());

	if(!image.success || !image.data) {
		m->shouldSaveShutdown = false;
		TurnOffLoad(m);
		if(image.data) FreeData(image.data);
		MessageBox(m->hwnd, image.error.c_str(), "Error with image load", MB_OK | MB_ICONERROR);
		ResetCoordinates(m);
		return LI_Failed;
	}

	// Test here
	if(!CheckOpenGLCompat(m, image.width, image.height)) {
		MessageBox(m->hwnd, "Texture exceeds max OpenGL texture size", "Error with image load", MB_OK | MB_ICONERROR);
		return LI_Failed;
	}

	// Do it -->

	// clear properties
	m->undoData.clear();
	m->undoStep = 0;
	m->drawmode = false;
	TurnOffDraw(m);

	if (!isLeftRight) {
		clear_kvector();
	}

	TurnOnLoad(m);

	// nonreplace image
	RedrawSurface(m);
	
	m->fpath = kpath;
	
	if (m->imgdata) {
		FreeData(m->imgdata);
	}
	if (m->imgoriginaldata) {
		FreeData(m->imgoriginaldata);
	}

	m->imgdata = image.data;
	m->imgwidth = image.width;
	m->imgheight = image.height;

	if(!m->imgdata) {
		MessageBox(m->hwnd, "Unknown Error", "Failed to load", MB_OK | MB_ICONERROR);
	}

	m->imgoriginaldata = vismalloc(m->imgwidth * m->imgheight * 4, "New Image");
	memcpy(m->imgoriginaldata, m->imgdata, m->imgwidth * m->imgheight * 4);
	autozoom(m);
	m->smoothing = ((m->imgwidth * m->imgheight) > 2500);

	m->shouldSaveShutdown = false;

	TurnOffLoad(m);
	
	return LI_Success;
}



std::string OpenFileOpenDialog(HWND hwnd) {
	OPENFILENAME ofn = { 0 };
	TCHAR szFile[260] = { 0 };
	// Initialize remaining fields of OPENFILENAME structure
	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = hwnd;
	ofn.lpstrFile = szFile;
	ofn.nMaxFile = sizeof(szFile);
	ofn.lpstrFilter = "Supported Images (*.m45 *.irbo *.svg *.sfbb *.ico *.jpeg *.jpg *.png *.tga *.bmp *.psd; .gif; .hdr; .pic; .pnm)\0*.m45;*.irbo;*.svg;*.ico*;*.sfbb;*.jpeg;*.jpg;*.png;*.tga;*.bmp;*.psd;*.gif;*.hdr;*.pic;*.pnm\0Every File\0*.*\0";
	ofn.nFilterIndex = 1;
	ofn.lpstrFileTitle = NULL;
	ofn.nMaxFileTitle = 0;
	ofn.lpstrInitialDir = NULL;
	ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

	if (GetOpenFileName(&ofn) == TRUE) {
		return std::string(ofn.lpstrFile);
	}

	return std::string("Invalid");
}

void PrepareOpenImage(GlobalParams* m) {
	std::string res = "Invalid";

	
	res = OpenFileOpenDialog(m->hwnd);
	


	if (res != "Invalid") {
		OpenImageFromPath(m, res, false);
	}
}
