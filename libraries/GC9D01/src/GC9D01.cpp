#include <GC9D01.h>
#include <GC9D01_Defines.h>


#define SWAP_INT16(a, b)	{ int16_t t = a; a = b; b = t; }


GC9D01::GC9D01(const uint8_t rst, const uint8_t dc, const uint8_t cs, const uint8_t sck, const uint8_t mosi, const uint8_t blk)
{
	_rstPin           = rst;
	_dcPin            = dc;
	_csPin            = cs;
	_sckPin           = sck;
	_mosiPin          = mosi;
	_blkPin           = blk;
	_spiSettings      = SPISettings(40*MHZ, MSBFIRST, SPI_MODE0);
	_initStatus       = INIT_NONE;
	_inverse          = false;
	_madctl           = MADCTL_RGB;
	_displayOn        = true;
	_brightness       = 255;
	_buffer           = nullptr;
	_backColor        = COLOR_BLACK;
	_transparentColor = COLOR_BLACK;
}

GC9D01::~GC9D01()
{
	if (_buffer)
	{
		free(_buffer);
		_buffer = nullptr;
	}
	
	if (_initStatus & INIT_PWM_BLK)
	{
#if ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
		ledcDetach(_blkPin);
#else
		ledcDetachPin(_blkPin);
#endif
	}
	
	if (_initStatus & INIT_SPI_BUS)
	{
		SPI.end();
	}
}

bool GC9D01::getInverse() const
{
	return _inverse;
}

void GC9D01::setInverse(const bool inverse)
{
	if (inverse != _inverse)
	{
		_inverse = inverse;
		
		writeCommand(_inverse ? CMD_INVON : CMD_INVOFF);
		delay_ms(T_CMD_MS);
	}
}

GC9D01::mirror_t GC9D01::getMirror() const
{
	return (mirror_t)(_madctl & (MADCTL_MX | MADCTL_MY));
}

void GC9D01::setMirror(const mirror_t mirror)
{
	uint8_t newMadctl = (_madctl & ~(MADCTL_MX | MADCTL_MY)) | ((uint8_t)mirror & (MADCTL_MX | MADCTL_MY));
	
	if (newMadctl != _madctl && (_initStatus & INIT_SPI_BUS))
	{
		_madctl = newMadctl;
		
		SPI.beginTransaction(_spiSettings);
		digitalWrite(_csPin, CS_SELECTED);
		
		digitalWrite(_dcPin, DC_COMMAND);
		writeByte(CMD_MADCTL);
		
		digitalWrite(_dcPin, DC_DATA);
		writeByte(_madctl);
		
		digitalWrite(_csPin, CS_DESELECTED);
		SPI.endTransaction();
		
		delay_ms(T_CMD_MS);
		
		update();
	}
}

bool GC9D01::getOn() const
{
	return _displayOn;
}

void GC9D01::setOn(const bool on)
{
	if (on == _displayOn)
	{
		return;
	}
	
	if (_displayOn = on)
	{
		writeCommand(CMD_SLPOUT);
		delay_ms(T_CMD_LT_MS);
		
		writeCommand(CMD_DISPON);
		delay_ms(T_CMD_DISPON_MS);
		
		uint8_t br = 0;
		while (br < _brightness)
		{
			setBacklight(++br);
			delay_ms(1);
		}
	}
	else
	{
		uint8_t br = _brightness;
		while (br > 0)
		{
			setBacklight(--br);
			delay_ms(1);
		}
		
		writeCommand(CMD_DISPOFF);
		delay_ms(T_CMD_DISPON_MS);
		
		writeCommand(CMD_SLPIN);
		delay_ms(T_CMD_LT_MS);
	}
}

uint8_t GC9D01::getBrightness() const
{
	return _brightness;
}

void GC9D01::setBrightness(const uint8_t brightness)
{
	if (brightness != _brightness)
	{
		_brightness = brightness;
		
		if (_displayOn)
		{
			setBacklight(_brightness);
		}
	}
}

color_t GC9D01::getBackColor() const
{
	return _backColor;
}

void GC9D01::setBackColor(const color_t backcolor)
{
	_backColor = backcolor;
}

color_t GC9D01::geTransparentColor() const
{
	return _transparentColor;
}

void GC9D01::setTransparentColor(const color_t transparentcolor)
{
	_transparentColor = transparentcolor;
}

inline void GC9D01::writeByte(const uint8_t b)
{
	SPI.transfer(b);
}

void GC9D01::writeCommand(const uint8_t command)
{
	if (!(_initStatus & INIT_SPI_BUS))
	{
		return;
	}
	
	SPI.beginTransaction(_spiSettings);
	digitalWrite(_dcPin, DC_COMMAND);
	digitalWrite(_csPin, CS_SELECTED);
	writeByte(command);
	digitalWrite(_csPin, CS_DESELECTED);
	SPI.endTransaction();
}

void GC9D01::init()
{
	SPI.beginTransaction(_spiSettings);
	digitalWrite(_csPin, CS_SELECTED);
	
	const uint8_t *commands = GC9D01InitCommands;
	uint8_t        command;
	while ((command = pgm_read_byte(commands++)) != INIT_END_MARKER)
	{
		digitalWrite(_dcPin, DC_COMMAND);
		writeByte(command);
		
		uint8_t count = pgm_read_byte(commands++);
		uint8_t delay = count & INIT_DELAY_FLAG;
		count        &= ~INIT_DELAY_FLAG;
		
		if (count > 0)
		{
			digitalWrite(_dcPin, DC_DATA);
			
			while (count--)
			{
				writeByte(pgm_read_byte(commands++));
			}
		}
		
		if (delay)
		{
			digitalWrite(_csPin, CS_DESELECTED);
			delay_ms(pgm_read_byte(commands++));
			digitalWrite(_csPin, CS_SELECTED);
		}
	}
	
	digitalWrite(_csPin, CS_DESELECTED);
	SPI.endTransaction();
}

inline void GC9D01::setBacklight(const uint8_t level)
{
	if (_initStatus & INIT_PWM_BLK)
	{
#if ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
		ledcWrite(_blkPin, level);
#else
		ledcWrite(0, level);
#endif
	}
}

void GC9D01::beginWriteRegion(const uint8_t x, const uint8_t y, const uint8_t w, const uint8_t h)
{
	uint8_t xEnd = x + w - 1;
	uint8_t yEnd = y + h - 1;
	
	SPI.beginTransaction(_spiSettings);
	
	digitalWrite(_csPin, CS_SELECTED);
	digitalWrite(_dcPin, DC_COMMAND);
	writeByte(CMD_CASET);
	digitalWrite(_dcPin, DC_DATA);
	writeByte(0x00);
	writeByte(x);
	writeByte(0x00);
	writeByte(xEnd);
	digitalWrite(_csPin, CS_DESELECTED);
	
	digitalWrite(_csPin, CS_SELECTED);
	digitalWrite(_dcPin, DC_COMMAND);
	writeByte(CMD_RASET);
	digitalWrite(_dcPin, DC_DATA);
	writeByte(0x00);
	writeByte(y);
	writeByte(0x00);
	writeByte(yEnd);
	digitalWrite(_csPin, CS_DESELECTED);
	
	digitalWrite(_csPin, CS_SELECTED);
	digitalWrite(_dcPin, DC_COMMAND);
	writeByte(CMD_RAMWR);
	digitalWrite(_dcPin, DC_DATA);
}

void GC9D01::endWriteRegion()
{
	digitalWrite(_csPin, CS_DESELECTED);
	SPI.endTransaction();
}

void GC9D01::drawCircleHelper(const int16_t x0, const int16_t y0, const int16_t r, const uint8_t cornername, const color_t color)
{
	int16_t f     = 1 - r;
	int16_t ddF_x = 1;
	int16_t ddF_y = -2 * r;
	int16_t x     = 0;
	int16_t y     = r;
	
	while (x < y)
	{
		if (f >= 0)
		{
			y--;
			ddF_y += 2;
			f     += ddF_y;
		}
		
		x++;
		ddF_x += 2;
		f     += ddF_x;
		
		if (cornername & 0x4)
		{
			drawPixel(x0 + x, y0 + y, color);
			drawPixel(x0 + y, y0 + x, color);
		}
		if (cornername & 0x2)
		{
			drawPixel(x0 + x, y0 - y, color);
			drawPixel(x0 + y, y0 - x, color);
		}
		if (cornername & 0x8)
		{
			drawPixel(x0 - y, y0 + x, color);
			drawPixel(x0 - x, y0 + y, color);
		}
		if (cornername & 0x1)
		{
			drawPixel(x0 - y, y0 - x, color);
			drawPixel(x0 - x, y0 - y, color);
		}
	}
}

void GC9D01::fillCircleHelper(const int16_t x0, const int16_t y0, const int16_t r, const uint8_t corners, const int16_t delta, const color_t color)
{
	int16_t f     = 1 - r;
	int16_t ddF_x = 1;
	int16_t ddF_y = -2 * r;
	int16_t x     = 0;
	int16_t y     = r;
	int16_t px    = x;
	int16_t py    = y;
	
	while (x < y)
	{
		if (f >= 0)
		{
			y--;
			ddF_y += 2;
			f     += ddF_y;
		}
		
		x++;
		ddF_x += 2;
		f     += ddF_x;
		
		if (x < (y + 1))
		{
			if (corners & 1)
			{
				drawFastVLine(x0 + x, y0 - y, 2 * y + 1 + delta, color);
			}
			
			if (corners & 2)
			{
				drawFastVLine(x0 - x, y0 - y, 2 * y + 1 + delta, color);
			}
		}
		
		if (y != py)
		{
			if (corners & 1)
			{
				drawFastVLine(x0 + py, y0 - px, 2 * px + 1 + delta, color);
			}
			
			if (corners & 2)
			{
				drawFastVLine(x0 - py, y0 - px, 2 * px + 1 + delta, color);
			}
			
			py = y;
		}
		
		px = x;
	}
}

void GC9D01::begin()
{
	if (_dcPin == (uint8_t)(-1) || _sckPin == (uint8_t)(-1) || _mosiPin == (uint8_t)(-1) || _csPin == (uint8_t)(-1))
	{
		return;
	}
	
	if (!_buffer)
	{
		_buffer = (color_t*)malloc((uint32_t)LCD_WIDTH * LCD_HEIGHT * sizeof(color_t));
	}
	
	pinMode(_dcPin, OUTPUT);
	pinMode(_csPin, OUTPUT);
	digitalWrite(_csPin, CS_DESELECTED);
	digitalWrite(_dcPin, DC_COMMAND);
	
	if (_blkPin != (uint8_t)(-1))
	{
#if ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
		ledcAttach(_blkPin, 5*KHZ, 8);
#else
		ledcSetup(0, 5*KHZ, 8);
		ledcAttachPin(_blkPin, 0);
#endif
		_initStatus |= INIT_PWM_BLK;
		setBacklight(0);
	}
	
	delay_ms(T_POWER_UP_MS);
	
	SPI.begin(_sckPin, -1, _mosiPin, _csPin);
	_initStatus |= INIT_SPI_BUS;
	
	if (_rstPin != (uint8_t)(-1))
	{
		pinMode(_rstPin, OUTPUT);
		digitalWrite(_rstPin, LOW);
		delay_ms(T_RESET_LOW_MS);
		digitalWrite(_rstPin, HIGH);
	}
	else
	{
		writeCommand(CMD_SWRESET);
	}
	delay_ms(T_RESET_HIGH_MS);
	
	init();
	clear();
	update();
	setBacklight(_brightness);
}

void GC9D01::update()
{
	if (!_buffer || !(_initStatus & INIT_SPI_BUS))
	{
		return;
	}
	
	uint8_t  chunk[SPI_BUF_PIXELS*sizeof(color_t)];
	uint32_t total = (uint32_t)LCD_WIDTH * LCD_HEIGHT;
	uint32_t index = 0;
	
	beginWriteRegion(0, 0, LCD_WIDTH, LCD_HEIGHT);
	
	while (index < total)
	{
		uint32_t count = total - index;
		if (count > SPI_BUF_PIXELS)
		{
			count = SPI_BUF_PIXELS;
		}
		
		uint32_t end = index + count;
		uint32_t i   = 0;
		while (index < end)
		{
			color_t c  = _buffer[index++];
			chunk[i++] = HIGH_BYTE(c);
			chunk[i++] = LOW_BYTE(c);
		}
		
		SPI.writeBytes(chunk, count*sizeof(color_t));
	}
	
	endWriteRegion();
}

void GC9D01::updateRect(int16_t x, int16_t y, int16_t w, int16_t h)
{
	if (!_buffer || !(_initStatus & INIT_SPI_BUS))
	{
		return;
	}
	if (x >= LCD_WIDTH || y >= LCD_HEIGHT)
	{
		return;
	}
	if (x < 0)
	{
		w += x; 
		x  = 0;
	}
	if (y < 0)
	{
		h += y;
		y  = 0;
	}
	if ((x + w) > LCD_WIDTH)
	{
		w = LCD_WIDTH - x;
	}
	if ((y + h) > LCD_HEIGHT)
	{
		h = LCD_HEIGHT - y;
	}
	if (w <= 0 || h <= 0)
	{
		return;
	}
	
	if (w == 1)
	{
		if (x + 1 < LCD_WIDTH)
		{
			w = 2;
		}
		else if (x > 0)
		{
			x -= 1;
			w  = 2;
		}
	}
	
	uint8_t  chunk[SPI_BUF_PIXELS*sizeof(color_t)];
	uint32_t p = (uint32_t)LCD_WIDTH * y + x;
	uint32_t c = 0;
	
	beginWriteRegion(x, y, w, h);
	
	for (uint8_t i = 0; i < h; i++)
	{
		for (uint32_t j = 0, b = p; j < w; j++)
		{
			color_t cl = _buffer[b++];
			chunk[c++] = HIGH_BYTE(cl);
			chunk[c++] = LOW_BYTE(cl);
			
			if (c == sizeof(chunk))
			{
				SPI.writeBytes(chunk, c);
				c = 0;
			}
		}
		
		p += LCD_WIDTH;
	}
	if (c > 0)
	{
		SPI.writeBytes(chunk, c);
	}
	
	endWriteRegion();
}

void GC9D01::clear(const color_t color)
{
	if (!_buffer)
	{
		return;
	}
	
	uint32_t total = (uint32_t)LCD_WIDTH * LCD_HEIGHT;
	
	for (uint32_t i = 0; i < total; i++)
	{
		_buffer[i] = color;
	}
}

void GC9D01::clear()
{
	clear(_backColor);
}

void GC9D01::drawPixel(const int16_t x, const int16_t y, const color_t color)
{
	if (!_buffer || x < 0 || x >= LCD_WIDTH || y < 0 || y >= LCD_HEIGHT)
	{
		return;
	}
	
	_buffer[(uint16_t)y*LCD_WIDTH+x] = color;
}

void GC9D01::drawFastHLine(int16_t x, const int16_t y, int16_t w, const color_t color)
{
	if (!_buffer || y < 0 || y >= LCD_HEIGHT || w <= 0)
	{
		return;
	}
	if (x < 0)
	{
		w += x;
		x = 0;
	}
	if (x + w > LCD_WIDTH)
	{
		w = LCD_WIDTH - x;
	}
	if (w <= 0)
	{
		return;
	}
	
	color_t* row = &_buffer[(uint16_t)y*LCD_WIDTH+x];
	for (int16_t i = 0; i < w; i++)
	{
		row[i] = color;
	}
}

void GC9D01::drawFastVLine(const int16_t x, int16_t y, int16_t h, const color_t color)
{
	if (!_buffer || x < 0 || x >= LCD_WIDTH || h <= 0)
	{
		return;
	}
	if (y < 0)
	{
		h += y; 
		y  = 0;
	}
	if (y + h > LCD_HEIGHT)
	{
		h = LCD_HEIGHT - y;
	}
	if (h <= 0)
	{
		return;
	}
	
	color_t* ptr = &_buffer[(uint16_t)y*LCD_WIDTH+x];
	for (int16_t i = 0; i < h; i++)
	{
		*ptr = color;
		ptr += LCD_WIDTH;
	}
}

void GC9D01::drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, const color_t color)
{
	if (x0 == x1)
	{
		if (y0 > y1)
		{
			SWAP_INT16(y0, y1);
		}
		
		drawFastVLine(x0, y0, y1 - y0 + 1, color);
		
		return;
	}
	if (y0 == y1)
	{
		if (x0 > x1)
		{
			SWAP_INT16(x0, x1);
		}
		
		drawFastHLine(x0, y0, x1 - x0 + 1, color);
		
		return;
	}
	
	bool steep = abs(y1 - y0) > abs(x1 - x0);
	if (steep)
	{
		SWAP_INT16(x0, y0);
		SWAP_INT16(x1, y1);
	}
	if (x0 > x1)
	{
		SWAP_INT16(x0, x1);
		SWAP_INT16(y0, y1);
	}
	
	int16_t dx    = x1 - x0;
	int16_t dy    = abs(y1 - y0);
	int16_t err   = dx / 2;
	int16_t ystep = (y0 < y1) ? 1 : -1;
	
	for (; x0 <= x1; x0++)
	{
		if (steep)
		{
			drawPixel(y0, x0, color);
		}
		else
		{
			drawPixel(x0, y0, color);
		}
		
		err -= dy;
		if (err < 0)
		{
			y0 += ystep;
			err += dx;
		}
	}
}

void GC9D01::drawRect(const int16_t x, const int16_t y, const int16_t w, const int16_t h, const color_t color)
{
	if (w <= 0 || h <= 0)
	{
		return;
	}
	
	drawFastHLine(x, y, w, color);
	drawFastHLine(x, y + h - 1, w, color);
	drawFastVLine(x, y, h, color);
	drawFastVLine(x + w - 1, y, h, color);
}

void GC9D01::fillRect(int16_t x, int16_t y, int16_t w, int16_t h, const color_t color)
{
	if (!_buffer || w <= 0 || h <= 0)
	{
		return;
	}
	if (x >= LCD_WIDTH || y >= LCD_HEIGHT)
	{
		return;
	}
	if (x < 0)
	{
		w += x;
		x  = 0;
	}
	if (y < 0)
	{
		h += y;
		y  = 0;
	}
	if (x + w > LCD_WIDTH)
	{
		w = LCD_WIDTH - x;
	}
	if (y + h > LCD_HEIGHT)
	{
		h = LCD_HEIGHT - y;
	}
	if (w <= 0 || h <= 0)
	{
		return;
	}
	
	for (int16_t row = 0; row < h; row++)
	{
		color_t* dst = &_buffer[(uint16_t)(y+row)*LCD_WIDTH+x];
		for (int16_t col = 0; col < w; col++)
		{
			dst[col] = color;
		}
	}
}

void GC9D01::drawRoundRect(const int16_t x, const int16_t y, const int16_t w, const int16_t h, int16_t r, const color_t color)
{
	if (w <= 0 || h <= 0)
	{
		return;
	}
	
	int16_t max_r = ((w < h) ? w : h) / 2;
	if (r > max_r)
	{
		r = max_r;
	}
	
	drawFastHLine(x + r, y, w - 2 * r, color);
	drawFastHLine(x + r, y + h - 1, w - 2 * r, color);
	drawFastVLine(x, y + r, h - 2 * r, color);
	drawFastVLine(x + w - 1, y + r, h - 2 * r, color);
	drawCircleHelper(x + r, y + r, r, 1, color);
	drawCircleHelper(x + w - r - 1, y + r, r, 2, color);
	drawCircleHelper(x + w - r - 1, y + h - r - 1, r, 4, color);
	drawCircleHelper(x + r, y + h - r - 1, r, 8, color);
}

void GC9D01::fillRoundRect(const int16_t x, const int16_t y, const int16_t w, const int16_t h, int16_t r, const color_t color)
{
	if (w <= 0 || h <= 0)
	{
		return;
	}
	
	int16_t max_r = ((w < h) ? w : h) / 2;
	if (r > max_r)
	{
		r = max_r;
	}
	
	fillRect(x + r, y, w - 2 * r, h, color);
	fillCircleHelper(x + w - r - 1, y + r, r, 1, h - 2 * r - 1, color);
	fillCircleHelper(x + r, y + r, r, 2, h - 2 * r - 1, color);
}

void GC9D01::drawCircle(const int16_t x0, const int16_t y0, const int16_t r, const color_t color)
{
	if (r < 0)
	{
		return;
	}
	
	int16_t f     = 1 - r;
	int16_t ddF_x = 1;
	int16_t ddF_y = -2 * r;
	int16_t x     = 0;
	int16_t y     = r;
	
	drawPixel(x0, y0 + r, color);
	drawPixel(x0, y0 - r, color);
	drawPixel(x0 + r, y0, color);
	drawPixel(x0 - r, y0, color);
	
	while (x < y)
	{
		if (f >= 0)
		{
			y--;
			ddF_y += 2;
			f     += ddF_y;
		}
		
		x++;
		ddF_x += 2;
		f     += ddF_x;
		
		drawPixel(x0 + x, y0 + y, color);
		drawPixel(x0 - x, y0 + y, color);
		drawPixel(x0 + x, y0 - y, color);
		drawPixel(x0 - x, y0 - y, color);
		drawPixel(x0 + y, y0 + x, color);
		drawPixel(x0 - y, y0 + x, color);
		drawPixel(x0 + y, y0 - x, color);
		drawPixel(x0 - y, y0 - x, color);
	}
}

void GC9D01::fillCircle(const int16_t x0, const int16_t y0, const int16_t r, const color_t color)
{
	if (r < 0)
	{
		return;
	}
	
	drawFastVLine(x0, y0 - r, 2 * r + 1, color);
	fillCircleHelper(x0, y0, r, 3, 0, color);
}

void GC9D01::drawTriangle(const int16_t x0, const int16_t y0, const int16_t x1, const int16_t y1, const int16_t x2, const int16_t y2, const color_t color)
{
	drawLine(x0, y0, x1, y1, color);
	drawLine(x1, y1, x2, y2, color);
	drawLine(x2, y2, x0, y0, color);
}

void GC9D01::fillTriangle(int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2, const color_t color)
{
	int16_t a; 
	int16_t b; 
	int16_t y; 
	int16_t last;
	
	if (y0 > y1)
	{
		SWAP_INT16(y0, y1); 
		SWAP_INT16(x0, x1);
	}
	if (y1 > y2)
	{
		SWAP_INT16(y2, y1); 
		SWAP_INT16(x2, x1);
	}
	if (y0 > y1)
	{
		SWAP_INT16(y0, y1); 
		SWAP_INT16(x0, x1);
	}
	
	if (y0 == y2)
	{
		a = x0;
		b = x0;
		
		if (x1 < a)
		{
			a = x1;
		}
		else if (x1 > b)
		{
			b = x1;
		}
		
		if (x2 < a)
		{
			a = x2;
		}
		else if (x2 > b)
		{
			b = x2;
		}
		
		drawFastHLine(a, y0, b - a + 1, color);
		
		return;
	}
	
	int16_t dx01 = x1 - x0; 
	int16_t dy01 = y1 - y0;
	int16_t dx02 = x2 - x0; 
	int16_t dy02 = y2 - y0;
	int16_t dx12 = x2 - x1; 
	int16_t dy12 = y2 - y1;
	int32_t sa   = 0; 
	int32_t sb   = 0;
	
	last = (y1 == y2) ? y1 : y1 - 1;
	
	for (y = y0; y <= last; y++)
	{
		a   = x0 + sa / dy01;
		b   = x0 + sb / dy02;
		sa += dx01;
		sb += dx02;
		
		if (a > b)
		{
			SWAP_INT16(a, b);
		}
		
		drawFastHLine(a, y, b - a + 1, color);
	}
	
	sa = (int32_t)dx12 * (y - y1);
	sb = (int32_t)dx02 * (y - y0);
	
	for (; y <= y2; y++)
	{
		a   = x1 + sa / dy12;
		b   = x0 + sb / dy02;
		sa += dx12;
		sb += dx02;
		
		if (a > b)
		{
			SWAP_INT16(a, b);
		}
		
		drawFastHLine(a, y, b - a + 1, color);
	}
}

void GC9D01::print(const int16_t x, const int16_t y, const color_t fore, const color_t back, const char symbol, const bool transparent)
{
	if (_buffer == nullptr)
	{
		return;
	}
	
	if (x >= LCD_WIDTH || y >= LCD_HEIGHT || (x + CHAR_WIDTH) <= 0 || (y + CHAR_HEIGHT) <= 0)
	{
		return;
	}
	
	uint8_t c = (uint8_t)symbol;
	
	if (c < CHARMAP_OFFSET)
	{
		c = LATIN_LAST;
	}
#if (CHAR_SET == CHARSET_CYRILLIC)
	else if ((c & 0xEF) == 0xA8) // 0xA8='Ё', 0xB8='ё', 0xC5='Е'  0xE5='е'
	{
		c = ((c == 0xA8) ? 0xC5 : 0xE5) - CYRILLIC_OFFSET;
	}
	else if (c >= CYRILLIC_FIRST)
	{
		c -= CYRILLIC_OFFSET;
	}
#endif
#if (CHAR_SET == CHARSET_LATIN)
	else if (c > LATIN_LAST)
	{
		c = LATIN_LAST;
	}
#endif
	
	const uint8_t* image  = &Charmap[(c - CHARMAP_OFFSET) * CHAR_WIDTH];
	color_t*       buffer = &_buffer[(uint16_t)y * LCD_WIDTH + x];
	
	int16_t dx = x;
	for (uint8_t i = 0; i < CHAR_WIDTH; i++, dx++, image++, buffer++)
	{
		if (dx >= LCD_WIDTH)
		{
			break;
		}
		
		if (dx >= 0)
		{
			uint8_t  column = pgm_read_byte(image);
			color_t* bufptr = buffer;
			
			int16_t dy = y;
			for (uint8_t j = 0; j < CHAR_HEIGHT; j++, dy++, bufptr += LCD_WIDTH)
			{
				if (dy >= LCD_HEIGHT)
				{
					break;
				}
				
				if (dy >= 0)
				{
					if (column & (BYTE_LSB << j))
					{
						*bufptr = fore;
					}
					else if (!transparent)
					{
						*bufptr = back;
					}
				}
			}
		}
	}
}

void GC9D01::print(const int16_t x, const int16_t y, const color_t color, char symbol)
{
	print(x, y, color, _backColor, symbol, true);
}

void GC9D01::print(int16_t x, int16_t y, const color_t fore, const color_t back, const char* text, const bool transparent)
{
	if (text == nullptr)
	{
		return;
	}
	
	int16_t startX = x;
	
	while (*text)
	{
		if (*text == '\r')
		{
			x = startX;
		}
		else if (*text == '\n')
		{
			x  = startX;
			y += CHAR_HEIGHT;
		}
		else
		{
			if (startX >= 0 && (x + CHAR_WIDTH) > LCD_WIDTH)
			{
				x  = startX;
				y += CHAR_HEIGHT;
			}
			
			if (y >= LCD_HEIGHT)
			{
				break;
			}
			
			print(x, y, fore, back, *text, transparent);
			x += CHAR_WIDTH + 1;
		}
		
		text++;
	}
}

void GC9D01::print(const int16_t x, const int16_t y, const color_t color, const char* text)
{
	print(x, y, color, _backColor, text, true);
}

void GC9D01::print(const int16_t x, const int16_t y, const color_t fore, const color_t back, const String& text)
{
	print(x, y, fore, back, text.c_str(), false);
}

void GC9D01::print(const int16_t x, const int16_t y, const color_t color, const String& text)
{
	print(x, y, color, _backColor, text.c_str(), true);
}

void GC9D01::printf(const int16_t x, const int16_t y, const color_t fore, const color_t back, const char *format, ...)
{
	char buffer[256];
	va_list args;
	
	va_start(args, format);
	vsnprintf(buffer, sizeof(buffer), format, args);
	va_end(args);
	
	print(x, y, fore, back, buffer, false);
}

void GC9D01::printf(const int16_t x, const int16_t y, const color_t color, const char *format, ...)
{
	char buffer[256];
	va_list args;
	
	va_start(args, format);
	vsnprintf(buffer, sizeof(buffer), format, args);
	va_end(args);
	
	print(x, y, color, _backColor, buffer, true);
}

void GC9D01::drawBitmap(const int16_t x, const int16_t y, const uint8_t w, const uint8_t h, const color_t* bitmap, const bool transparent)
{
	if (_buffer == nullptr || bitmap == nullptr)
	{
		return;
	}
	
	if (w == 0 || h == 0 || x >= LCD_WIDTH || y >= LCD_HEIGHT || (x + w) <= 0 || (y + h) <= 0)
	{
		return;
	}
	
	color_t* buffer = &_buffer[(uint16_t)y * LCD_WIDTH + x];
	
	int16_t dy = y;
	for (uint8_t row = 0; row < h; row++, dy++, buffer += LCD_WIDTH, bitmap += w)
	{
		if (dy >= LCD_HEIGHT)
		{
			break;
		}
		
		if (dy >= 0)
		{
			color_t* bufptr = buffer;
			
			int16_t dx = x;
			for (uint8_t col = 0; col < w; col++, dx++, bufptr++)
			{
				if (dx >= LCD_WIDTH)
				{
					break;
				}
				
				if (dx >= 0)
				{
					color_t c = pgm_read_word(bitmap+col);
					
					if (!transparent || c != _transparentColor)
					{
						*bufptr = c;
					}
				}
			}
		}
	}
}

bool GC9D01::drawBmp(int16_t x, int16_t y, int16_t w, int16_t h, const char* path, const bool transparent)
{
	if (_buffer == nullptr || path == nullptr)
	{
		return false;
	}
	
	if (w <= 0 || h <= 0 || x >= LCD_WIDTH || y >= LCD_HEIGHT)
	{
		return false;
	}
	
	File file = LittleFS.open(path, "r");
	if (!file)
	{
		return false;
	}
	
	/*
	BMP_FILE_HEADER:
		0000: uint16_t Type
		0002: uint32_t Size
		0006: uint16_t Reserved1
		0008: uint16_t Reserved2
		000A: uint32_t Offset
	BMP_INFO_HEADER:
		0000: uint32_t Size
		0004: uint32_t Width
		0008: uint32_t Height
		000C: uint16_t Planes
		000E: uint16_t BitCount
		0010: uint32_t Compression
		0014: uint32_t ImageSize
		0018: uint32_t PxPerMeterX
		001C: uint32_t PxPerMeterY
		0020: uint32_t ColorUsed
		0024: uint32_t ColorImport
	*/
	uint8_t header[54];
	if (file.read(header, sizeof(header)) != sizeof(header))
	{
		file.close();
		return false;
	}
	
	if (header[0] != 'B' || header[1] != 'M')
	{
		file.close();
		return false;
	}
	
	uint32_t imageOffset = *(uint32_t*)&header[10];
	int32_t  bmpWidth    = *(int32_t*)&header[18];
	int32_t  bmpHeight   = *(int32_t*)&header[22];
	uint16_t planes      = *(uint16_t*)&header[26];
	uint16_t bitCount    = *(uint16_t*)&header[28];
	uint32_t compression = *(uint32_t*)&header[30];
	
	if (bmpWidth <= 0 || bmpHeight == 0 || planes != 1 || bitCount != 24 || compression != 0)
	{
		file.close();
		return false;
	}
	
	int32_t dir = bmpHeight < 0 ? +1 : -1;
	if (dir == +1)
	{
		bmpHeight = -bmpHeight;
	}
	
	if (w > bmpWidth)
	{
		w = bmpWidth;
	}
	if (h > bmpHeight)
	{
		h = bmpHeight;
	}
	
	int16_t col = 0;
	int16_t row = 0;
	
	if (x < 0)
	{
		col = -x;
		w  += x;
		x   = 0;
	}
	if (y < 0)
	{
		row = -y;
		h  += y;
		y   = 0;
	}
	if ((x + w) > LCD_WIDTH)
	{
		w = LCD_WIDTH - x;
	}
	if ((y + h) > LCD_HEIGHT)
	{
		h = LCD_HEIGHT - y;
	}
	
	if (w <= 0 || h <= 0)
	{
		file.close();
		return true;
	}
	
	uint32_t rowSize  = ((uint32_t)bmpWidth * 3 + 3) & ~3;
	uint32_t rowBytes = (uint32_t)w * 3;
	uint8_t* buffer   = (uint8_t*)malloc(rowBytes);
	
	if (!buffer)
	{
		file.close();
		return false;
	}
	
	uint32_t pos = imageOffset + (uint32_t)(dir == +1 ? row : (bmpHeight-1 - row)) * rowSize + (uint32_t)col * 3;
	color_t* buf = &_buffer[(uint16_t)y * LCD_WIDTH + x];
	
	dir *= rowSize;
	
	for (int16_t i = 0; i < h; i++, pos += dir, buf += LCD_WIDTH)
	{
		if (file.position() != pos)
		{
			file.seek(pos);
		}
		
		if (file.read(buffer, rowBytes) != rowBytes)
		{
			break;
		}
		
		uint8_t* src = buffer;
		color_t* dst = buf;
		
		for (int16_t j = 0; j < w; j++)
		{
			uint8_t b = *src++;
			uint8_t g = *src++;
			uint8_t r = *src++;
			
			color_t color = RGB(r, g, b);
			
			if (!transparent || color != _transparentColor)
			{
				*dst++ = color;
			}
		}
	}
	
	free(buffer);
	file.close();
	return true;
}

bool GC9D01::drawBmp(const int16_t x, const int16_t y, const char* path, const bool transparent)
{
	return drawBmp(x, y, LCD_WIDTH, LCD_HEIGHT, path, transparent);
}