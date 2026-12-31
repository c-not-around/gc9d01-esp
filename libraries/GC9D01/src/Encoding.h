#ifndef _ENCODING_H
#define _ENCODING_H


#include <Common.h>
#include <Charmap.h>


void utf8ToCp1251(char* str)
{
	if (!str)
	{
		return;
	}
	
	uint8_t* src = (uint8_t*)str;
	uint8_t* dst = (uint8_t*)str;
	
	while (*src)
	{
		uint8_t c = *src;
		
		if (c < 0x80) // 1-byte ASCII
		{
			*dst++ = *src++;
		}
		else if ((c & 0xE0) == 0xC0) // 2-byte sequence UTF-8
		{
			uint8_t next = *(src + 1);
			
			if (!next)
			{
				break;
			}
			
			if (c == 0xD0 && next >= 0x90 && next <= 0xBF)
			{
				*dst++ = next + 0x30; // 'А'..'Я', 'а'..'п'
			}
			else if (c == 0xD1 && next >= 0x80 && next <= 0x8F)
			{
				*dst++ = next + 0x70; // 'р'..'я'
			}
			else if (c == 0xD0 && next == 0x81)
			{
				*dst++ = 0xA8; // 'Ё'
			}
			else if (c == 0xD1 && next == 0x91)
			{
				*dst++ = 0xB8; // 'ё'
			}
			else
			{
				*dst++ = LATIN_LAST; // Unsupported 2-byte symbol -> 1 dummy
			}
			
			src += 2;
		}
		else if ((c & 0xF0) == 0xE0) // 3-byte symbol UTF-8
		{
			if (!*(src + 1) || !*(src + 2))
			{
				break;
			}
			
			*dst++ = LATIN_LAST;
			src   += 3;
		}
		else if ((c & 0xF8) == 0xF0) // 4-byte symbol UTF-8 (emoji)
		{
			if (!*(src + 1) || !*(src + 2) || !*(src + 3))
			{
				break;
			}
			
			*dst++ = LATIN_LAST;
			src   += 4;
		}
		else
		{
			src++; // Corrupted start/continuation byte
		}
	}
	
	*dst = '\0';
}


#endif