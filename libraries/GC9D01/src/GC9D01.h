#ifndef _GC9D01_H
#define _GC9D01_H


#include <Common.h>
#include <SPI.h>
#include <Colors.h>
#include <Charmap.h>


class GC9D01
{
	/* Types */
	public:    enum class mirror_t : uint8_t
	{
		NONE      = 0x00,
		AXIS_X    = 0x40,
		AXIS_Y    = 0x80,
		AXIS_BOTH = 0xC0
	};
	
	/* Constatnts */
	private:   static const uint8_t  INIT_NONE      = 0x00;
	private:   static const uint8_t  INIT_PWM_BLK   = 0x01;
	private:   static const uint8_t  INIT_SPI_BUS   = 0x02;
	private:   static const bool     CS_SELECTED    = false;
	private:   static const bool     CS_DESELECTED  = true;
	private:   static const bool     DC_COMMAND     = false;
	private:   static const bool     DC_DATA        = true;
	private:   static const uint16_t SPI_BUF_PIXELS = 32;
	public:    static const uint8_t  LCD_WIDTH      = 160;
	public:    static const uint8_t  LCD_HEIGHT     = 160;
	public:    static const uint8_t  TEXT_COLUMNS   = LCD_WIDTH / (CHAR_WIDTH + 1);
	public:    static const uint8_t  TEXT_ROWS      = LCD_HEIGHT / CHAR_HEIGHT;
	
	/* Fields */
	private:   uint8_t     _rstPin;
	private:   uint8_t     _dcPin;
	private:   uint8_t     _csPin;
	private:   uint8_t     _sckPin;
	private:   uint8_t     _mosiPin;
	private:   uint8_t     _blkPin;
	private:   SPISettings _spiSettings;
	private:   uint8_t     _initStatus;
	private:   uint8_t     _inverse;
	private:   uint8_t     _madctl;
	private:   bool        _displayOn;
	private:   uint8_t     _brightness;
	private:   color_t*    _buffer;
	private:   color_t     _backColor;
	private:   color_t     _transparentColor;
	
	/* Ctors */
	public:    GC9D01(const uint8_t rst, const uint8_t dc, const uint8_t cs, const uint8_t sck, const uint8_t mosi, const uint8_t blk);
	public:    virtual ~GC9D01();
	
	/* Properties */
	public:    bool getInverse() const;
	public:    void setInverse(const bool inverse);
	public:    mirror_t getMirror() const;
	public:    void setMirror(const mirror_t mirror);
	public:    bool getOn() const;
	public:    void setOn(const bool on);
	public:    uint8_t getBrightness() const;
	public:    void setBrightness(const uint8_t brightness);
	public:    color_t getBackColor() const;
	public:    void setBackColor(const color_t backcolor);
	public:    color_t geTransparentColor() const;
	public:    void setTransparentColor(const color_t transparentcolor);
	
	/* Methods */
	private:   inline void writeByte(const uint8_t b);
	private:   void writeCommand(const uint8_t command);
	private:   void init();
	private:   inline void setBacklight(const uint8_t level);
	private:   void beginWriteRegion(const uint8_t x, const uint8_t y, const uint8_t w, const uint8_t h);
	private:   void endWriteRegion();
	private:   void drawCircleHelper(const int16_t x0, const int16_t y0, const int16_t r, const uint8_t cornername, const color_t color);
	private:   void fillCircleHelper(const int16_t x0, const int16_t y0, const int16_t r, const uint8_t corners, const int16_t delta, const color_t color);
	
	public:    void begin();
	public:    void update();
	public:    void updateRect(int16_t x, int16_t y, int16_t w, int16_t h);
	
	public:    void clear(const color_t color);
	public:    void clear();
	public:    void drawPixel(const int16_t x, const int16_t y, const color_t color);
	public:    void drawFastHLine(int16_t x, const int16_t y, int16_t w, const color_t color);
	public:    void drawFastVLine(const int16_t x, int16_t y, int16_t h, const color_t color);
	public:    void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, const color_t color);
	public:    void drawRect(const int16_t x, const int16_t y, const int16_t w, const int16_t h, const color_t color);
	public:    void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, const color_t color);
	public:    void drawRoundRect(const int16_t x, const int16_t y, const int16_t w, const int16_t h, int16_t r, const color_t color);
	public:    void fillRoundRect(const int16_t x, const int16_t y, const int16_t w, const int16_t h, int16_t r, const color_t color);
	public:    void drawCircle(const int16_t x0, const int16_t y0, const int16_t r, const color_t color);
	public:    void fillCircle(const int16_t x0, const int16_t y0, const int16_t r, const color_t color);
	public:    void drawTriangle(const int16_t x0, const int16_t y0, const int16_t x1, const int16_t y1, const int16_t x2, const int16_t y2, const color_t color);
	public:    void fillTriangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2, const color_t color);
	
	public:    void print(const int16_t x, const int16_t y, const color_t fore, const color_t back, const char symbol, const bool transparent = false);
	public:    void print(const int16_t x, const int16_t y, const color_t color, char symbol);
	public:    void print(int16_t x, int16_t y, const color_t fore, const color_t back, const char* text, const bool transparent = false);
	public:    void print(const int16_t x, const int16_t y, const color_t color, const char* text);
	public:    void print(const int16_t x, const int16_t y, const color_t fore, const color_t back, const String& text);
	public:    void print(const int16_t x, const int16_t y, const color_t color, const String& text);
	public:    void printf(const int16_t x, const int16_t y, const color_t fore, const color_t back, const char *format, ...);
	public:    void printf(const int16_t x, const int16_t y, const color_t color, const char *format, ...);
	
	public:    void drawBitmap(const int16_t x, const int16_t y, const uint8_t w, const uint8_t h, const color_t* bitmap, const bool transparent = false);
	public:    bool drawBmp(int16_t x, int16_t y, int16_t w, int16_t h, const char* path, const bool transparent = false);
	public:    bool drawBmp(const int16_t x, const int16_t y, const char* path, const bool transparent = false);
};


#endif