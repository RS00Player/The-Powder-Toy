#pragma once
#include "common/String.h"

enum class AppLocale : int
{
	English = 0,
	Farsi = 1,
};

AppLocale GetAppLocale();
void SetAppLocale(AppLocale locale);
String tr(String const &en, String const &fa);
String trLookup(String const &en);
bool IsAppRTL();
String ShapeArabic(String const &text);
String PrepareText(String const &text, bool rtl);
