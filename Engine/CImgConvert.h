#pragma once

class CTexture;
class CImgConvert
{
private:
	CTexture* m_pTex;

public:
	void AddAlpha();

public:
	CImgConvert();
	~CImgConvert();
};

