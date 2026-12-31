#include <Common.h>
#include <GC9D01.h>


const PROGMEM color_t testSprite[16*16] =
{
	0x0000,0x0000,0x0000,0x0000,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0x0000,0x0000,0x0000,0x0000,
	0x0000,0x0000,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0x0000,0x0000,
	0x0000,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0x0000,
	0x0000,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0x0000,
	0xFFE0,0xFFE0,0xFFE0,0xFFE0,0x0000,0x0000,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0x0000,0x0000,0xFFE0,0xFFE0,0xFFE0,0xFFE0,
	0xFFE0,0xFFE0,0xFFE0,0xFFE0,0x0000,0x0000,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0x0000,0x0000,0xFFE0,0xFFE0,0xFFE0,0xFFE0,
	0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,
	0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,
	0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,
	0xFFE0,0xFFE0,0xFFE0,0xF800,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xF800,0xFFE0,0xFFE0,0xFFE0,
	0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xF800,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xF800,0xFFE0,0xFFE0,0xFFE0,0xFFE0,
	0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xF800,0xF800,0xF800,0xF800,0xF800,0xF800,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,
	0x0000,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0x0000,
	0x0000,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0x0000,
	0x0000,0x0000,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0x0000,0x0000,
	0x0000,0x0000,0x0000,0x0000,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0xFFE0,0x0000,0x0000,0x0000,0x0000
};


GC9D01 lcd(26, 27, 5, 18, 23, 21); // RST, DC, CS, SCK, MOSI, BLK


color_t parseColor(String token)
{
	token.trim();
	token.toUpperCase();
	
	if (token == "BLACK")   return COLOR_BLACK;
	if (token == "RED")     return COLOR_RED;
	if (token == "GREEN")   return COLOR_GREEN;
	if (token == "BLUE")    return COLOR_BLUE;
	if (token == "YELLOW")  return COLOR_YELLOW;
	if (token == "CYAN")    return COLOR_CYAN;
	if (token == "MAGENTA") return COLOR_MAGENTA;
	if (token == "WHITE")   return COLOR_WHITE;
	if (token == "ORANGE")  return COLOR_ORANGE;
	if (token == "GRAY")    return COLOR_GRAY;
	
	return (color_t)strtol(token.c_str(), nullptr, 16);
}

String nextToken(String& str)
{
	str.trim();
	if (str.length() == 0) return "";
	int idx = str.indexOf(' ');
	if (idx == -1)
	{
		String res = str;
		str = "";
		return res;
	}
	String res = str.substring(0, idx);
	str = str.substring(idx + 1);
	return res;
}

void printHelp()
{
	Serial.println(F("\n=== GC9D01 UART TEST COMMANDS ==="));
	Serial.println(F("Colors: BLACK, RED, GREEN, BLUE, YELLOW, CYAN, MAGENTA, WHITE, ORANGE, GRAY or HEX (e.g. F800)"));
	Serial.println(F("--- Control ---"));
	Serial.println(F("  on <0|1>                       - Display sleep/on"));
	Serial.println(F("  bri <0..255>                   - Backlight brightness"));
	Serial.println(F("  inv <0|1>                      - Invert colors"));
	Serial.println(F("  mirror <0..3>                  - 0:NONE, 1:AXIS_X, 2:AXIS_Y, 3:AXIS_BOTH"));
	Serial.println(F("  back <col>                     - Set default background color"));
	Serial.println(F("--- Primitives ---"));
	Serial.println(F("  clear [col]                    - Clear screen (optional color)"));
	Serial.println(F("  pixel <x> <y> <col>            - Draw pixel"));
	Serial.println(F("  hline <x> <y> <w> <col>        - Horizontal line"));
	Serial.println(F("  vline <x> <y> <h> <col>        - Vertical line"));
	Serial.println(F("  line <x0> <y0> <x1> <y1> <col> - Line"));
	Serial.println(F("  rect <x> <y> <w> <h> <col>     - Rectangle"));
	Serial.println(F("  frect <x> <y> <w> <h> <col>    - Filled rectangle"));
	Serial.println(F("  rrect <x> <y> <w> <h> <r> <col>- Round rect"));
	Serial.println(F("  frrect <x> <y> <w> <h> <r> <col>- Filled round rect"));
	Serial.println(F("  circle <x> <y> <r> <col>       - Circle"));
	Serial.println(F("  fcircle <x> <y> <r> <col>      - Filled circle"));
	Serial.println(F("  tri <x0> <y0> <x1> <y1> <x2> <y2> <col>  - Triangle"));
	Serial.println(F("  ftri <x0> <y0> <x1> <y1> <x2> <y2> <col> - Filled triangle"));
	Serial.println(F("  sprite <x> <y>                 - 16x16 test bitmap"));
	Serial.println(F("  text <x> <y> <col> <msg>       - Transparent text"));
	Serial.println(F("  bgtext <x> <y> <fg> <bg> <msg> - Opaque text with background"));
	Serial.println(F("  demo                           - Full graphics demo\n"));
}

void runDemo()
{
	lcd.clear();
	lcd.drawCircle(80, 80, 78, COLOR_WHITE);
	lcd.drawCircle(80, 80, 76, COLOR_CYAN);
	
	lcd.fillRoundRect(35, 25, 90, 26, 6, COLOR_BLUE);
	lcd.drawRoundRect(35, 25, 90, 26, 6, COLOR_WHITE);
	lcd.print(46, 34, COLOR_YELLOW, "GC9D01 TEST");
	
	lcd.fillTriangle(40, 115, 65, 65, 90, 115, COLOR_GREEN);
	lcd.drawTriangle(40, 115, 65, 65, 90, 115, COLOR_WHITE);
	
	lcd.fillCircle(105, 90, 22, COLOR_RED);
	lcd.drawCircle(105, 90, 22, COLOR_YELLOW);
	
	lcd.drawLine(25, 125, 135, 125, COLOR_MAGENTA);
	lcd.drawBitmap(72, 132, 16, 16, testSprite);
	
	lcd.update();
}

void processCommand(String cmdLine)
{
	String cmd = nextToken(cmdLine);
	cmd.toLowerCase();
	
	if (cmd.length() == 0)
	{
		return;
	}
	
	if (cmd == "help" || cmd == "?")
	{
		printHelp();
	}
	else if (cmd == "demo")
	{
		runDemo();
		Serial.println(F("OK: demo"));
	}
	else if (cmd == "clear")
	{
		lcd.clear();
		lcd.update();
		Serial.println(F("OK: clear"));
	}
	else if (cmd == "on")
	{
		bool state = nextToken(cmdLine).toInt() != 0;
		lcd.setOn(state);
		Serial.printf("OK: displayOn(%d)\n", state);
	}
	else if (cmd == "bri")
	{
		long rawVal = nextToken(cmdLine).toInt();
		uint8_t val = constrain(rawVal, 0, 255);
		lcd.setBrightness(val);
		Serial.printf("OK: setBrightness(%u)\n", val);
	}
	else if (cmd == "inv")
	{
		bool state = nextToken(cmdLine).toInt() != 0;
		lcd.setInverse(state);
		Serial.printf("OK: inverse(%d)\n", state);
	}
	else if (cmd == "mirror")
	{
		int mode = nextToken(cmdLine).toInt();
		GC9D01::mirror_t m = GC9D01::mirror_t::NONE;
		switch (mode)
		{
			case 1:  m = GC9D01::mirror_t::AXIS_X;    break;
			case 2:  m = GC9D01::mirror_t::AXIS_Y;    break;
			case 3:  m = GC9D01::mirror_t::AXIS_BOTH; break;
			default: m = GC9D01::mirror_t::NONE;      break;
		}
		lcd.setMirror(m);
		Serial.printf("OK: setMirror(%d)\n", mode);
	}
	else if (cmd == "pixel")
	{
		int16_t x = nextToken(cmdLine).toInt();
		int16_t y = nextToken(cmdLine).toInt();
		color_t c = parseColor(nextToken(cmdLine));
		lcd.drawPixel(x, y, c);
		lcd.update();
		Serial.println(F("OK: pixel"));
	}
	else if (cmd == "hline")
	{
		int16_t x = nextToken(cmdLine).toInt();
		int16_t y = nextToken(cmdLine).toInt();
		int16_t w = nextToken(cmdLine).toInt();
		color_t c = parseColor(nextToken(cmdLine));
		lcd.drawFastHLine(x, y, w, c);
		lcd.update();
		Serial.println(F("OK: hline"));
	}
	else if (cmd == "vline")
	{
		int16_t x = nextToken(cmdLine).toInt();
		int16_t y = nextToken(cmdLine).toInt();
		int16_t h = nextToken(cmdLine).toInt();
		color_t c = parseColor(nextToken(cmdLine));
		lcd.drawFastVLine(x, y, h, c);
		lcd.update();
		Serial.println(F("OK: vline"));
	}
	else if (cmd == "line")
	{
		int16_t x0 = nextToken(cmdLine).toInt();
		int16_t y0 = nextToken(cmdLine).toInt();
		int16_t x1 = nextToken(cmdLine).toInt();
		int16_t y1 = nextToken(cmdLine).toInt();
		color_t c  = parseColor(nextToken(cmdLine));
		lcd.drawLine(x0, y0, x1, y1, c);
		lcd.update();
		Serial.println(F("OK: line"));
	}
	else if (cmd == "rect")
	{
		int16_t x = nextToken(cmdLine).toInt();
		int16_t y = nextToken(cmdLine).toInt();
		int16_t w = nextToken(cmdLine).toInt();
		int16_t h = nextToken(cmdLine).toInt();
		color_t c = parseColor(nextToken(cmdLine));
		lcd.drawRect(x, y, w, h, c);
		lcd.update();
		Serial.println(F("OK: rect"));
	}
	else if (cmd == "frect")
	{
		int16_t x = nextToken(cmdLine).toInt();
		int16_t y = nextToken(cmdLine).toInt();
		int16_t w = nextToken(cmdLine).toInt();
		int16_t h = nextToken(cmdLine).toInt();
		color_t c = parseColor(nextToken(cmdLine));
		lcd.fillRect(x, y, w, h, c);
		lcd.update();
		Serial.println(F("OK: frect"));
	}
	else if (cmd == "rrect")
	{
		int16_t x = nextToken(cmdLine).toInt();
		int16_t y = nextToken(cmdLine).toInt();
		int16_t w = nextToken(cmdLine).toInt();
		int16_t h = nextToken(cmdLine).toInt();
		int16_t r = nextToken(cmdLine).toInt();
		color_t c = parseColor(nextToken(cmdLine));
		lcd.drawRoundRect(x, y, w, h, r, c);
		lcd.update();
		Serial.println(F("OK: rrect"));
	}
	else if (cmd == "frrect")
	{
		int16_t x = nextToken(cmdLine).toInt();
		int16_t y = nextToken(cmdLine).toInt();
		int16_t w = nextToken(cmdLine).toInt();
		int16_t h = nextToken(cmdLine).toInt();
		int16_t r = nextToken(cmdLine).toInt();
		color_t c = parseColor(nextToken(cmdLine));
		lcd.fillRoundRect(x, y, w, h, r, c);
		lcd.update();
		Serial.println(F("OK: frrect"));
	}
	else if (cmd == "circle")
	{
		int16_t x = nextToken(cmdLine).toInt();
		int16_t y = nextToken(cmdLine).toInt();
		int16_t r = nextToken(cmdLine).toInt();
		color_t c = parseColor(nextToken(cmdLine));
		lcd.drawCircle(x, y, r, c);
		lcd.update();
		Serial.println(F("OK: circle"));
	}
	else if (cmd == "fcircle")
	{
		int16_t x = nextToken(cmdLine).toInt();
		int16_t y = nextToken(cmdLine).toInt();
		int16_t r = nextToken(cmdLine).toInt();
		color_t c = parseColor(nextToken(cmdLine));
		lcd.fillCircle(x, y, r, c);
		lcd.update();
		Serial.println(F("OK: fcircle"));
	}
	else if (cmd == "tri")
	{
		int16_t x0 = nextToken(cmdLine).toInt();
		int16_t y0 = nextToken(cmdLine).toInt();
		int16_t x1 = nextToken(cmdLine).toInt();
		int16_t y1 = nextToken(cmdLine).toInt();
		int16_t x2 = nextToken(cmdLine).toInt();
		int16_t y2 = nextToken(cmdLine).toInt();
		color_t c  = parseColor(nextToken(cmdLine));
		lcd.drawTriangle(x0, y0, x1, y1, x2, y2, c);
		lcd.update();
		Serial.println(F("OK: tri"));
	}
	else if (cmd == "ftri")
	{
		int16_t x0 = nextToken(cmdLine).toInt();
		int16_t y0 = nextToken(cmdLine).toInt();
		int16_t x1 = nextToken(cmdLine).toInt();
		int16_t y1 = nextToken(cmdLine).toInt();
		int16_t x2 = nextToken(cmdLine).toInt();
		int16_t y2 = nextToken(cmdLine).toInt();
		color_t c  = parseColor(nextToken(cmdLine));
		lcd.fillTriangle(x0, y0, x1, y1, x2, y2, c);
		lcd.update();
		Serial.println(F("OK: ftri"));
	}
	else if (cmd == "sprite")
	{
		int16_t x = nextToken(cmdLine).toInt();
		int16_t y = nextToken(cmdLine).toInt();
		lcd.drawBitmap(x, y, 16, 16, testSprite);
		lcd.update();
		Serial.println(F("OK: sprite"));
	}
	else if (cmd == "text")
	{
		int16_t x = nextToken(cmdLine).toInt();
		int16_t y = nextToken(cmdLine).toInt();
		color_t c = parseColor(nextToken(cmdLine));
		cmdLine.trim();
		lcd.print(x, y, c, cmdLine);
		lcd.update();
		Serial.println(F("OK: text"));
	}
	else if (cmd == "bgtext")
	{
		int16_t x  = nextToken(cmdLine).toInt();
		int16_t y  = nextToken(cmdLine).toInt();
		color_t fg = parseColor(nextToken(cmdLine));
		color_t bg = parseColor(nextToken(cmdLine));
		cmdLine.trim();
		lcd.print(x, y, fg, bg, cmdLine);
		lcd.update();
		Serial.println(F("OK: bgtext"));
	}
	else if (cmd == "image")
	{
		int16_t x = nextToken(cmdLine).toInt();
		int16_t y = nextToken(cmdLine).toInt();
		int16_t w = nextToken(cmdLine).toInt();
		int16_t h = nextToken(cmdLine).toInt();
		cmdLine.trim();
		bool rc = lcd.drawBmp(x, y, w, h, ("/"+cmdLine).c_str());
		if (rc)
		{
			lcd.update();
		}
		Serial.printf("image draw [%d;%d, %dx%d]:", x, y, w, h);
		Serial.println(rc ? F("OK") : F("FAIL"));
	}
	else if (cmd == "img")
	{
		cmdLine.trim();
		bool rc = lcd.drawBmp(0, 0, ("/"+cmdLine).c_str());
		if (rc)
		{
			lcd.update();
		}
		Serial.print(F("img: draw "));
		Serial.println(rc ? F("OK") : F("FAIL"));
	}
	else
	{
		Serial.println(F("ERR: Unknown command. Type 'help'"));
	}
}

void setup()
{
	Serial.begin(115200);
	delay_ms(100);
	
	if (!LittleFS.begin(true))
	{
		Serial.println("LFS fail!");
	}
	else
	{
		Serial.println("LFS ok.");
	}
	
	lcd.begin();
	
	if (lcd.drawBmp(0, 0, "/logo.bmp"))
	{
		lcd.update();
	}
	else
	{
		runDemo();
	}
	
	printHelp();
}

void loop()
{
	static String cmd = "";
	
	while (Serial.available() > 0)
	{
		char ch = (char)Serial.read();
		
		if (ch == '\n' || ch == '\r')
		{
			if (cmd.length() > 0)
			{
				processCommand(cmd);
				cmd = "";
			}
		}
		else
		{
			cmd += ch;
		}
	}
}