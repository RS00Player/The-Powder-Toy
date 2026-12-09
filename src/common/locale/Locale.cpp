#include "Locale.h"
#include "prefs/GlobalPrefs.h"
#include <map>
#include <vector>
#include <algorithm>

static AppLocale g_locale = AppLocale::English;

static std::map<String, String> faMap = {
	{ "Settings", "تنظیمات" },
	{ "OK", "تأیید" },
	{ "Cancel", "انصراف" },
	{ "Yes", "بله" },
	{ "No", "خیر" },
	{ "Language", "زبان" },
	{ "English", "English" },
	{ "Farsi", "فارسی" },
	{ "Heat simulation \bgIntroduced in version 34\nDisabled in version 48.2\nRe-enabled in version 96.0", "شبیه‌سازی گرما \bgاز نسخه ۳۴ اضافه شد\nدر نسخه ۴۸.۲ غیرفعال شد\nدر نسخه ۹۶.۰ دوباره فعال شد" },
	{ "Ambient heat simulation \bgCan cause odd behaviour when disabled", "شبیه‌سازی گرمای محیط \bgدر صورت غیرفعال بودن ممکن است رفتار عجیبی ایجاد کند" },
	{ "Newtonian gravity \bgMay cause poor performance on older computers", "گرانش نیوتنی \bgممکن است روی رایانه‌های قدیمی کند باشد" },
	{ "Water equalisation \bgMay cause poor performance with a lot of water", "یکسان‌سازی آب \bgبا مقدار زیاد آب ممکن است کندی ایجاد کند" },
	{ "Air simulation mode", "حالت شبیه‌سازی هوا" },
	{ "On", "روشن" },
	{ "Pressure off", "فشار خاموش" },
	{ "Velocity off", "سرعت خاموش" },
	{ "Off", "خاموش" },
	{ "No Update", "بدون به‌روزرسانی" },
	{ "Ambient air temperature", "دمای هوای محیط" },
	{ "Edge mode", "حالت لبه" },
	{ "Void", "خلأ" },
	{ "Solid", "جامد" },
	{ "Loop", "حلقه‌ای" },
	{ "Temperature scale", "مقیاس دما" },
	{ "Kelvin", "کلوین" },
	{ "Celsius", "سلسیوس" },
	{ "Fahrenheit", "فارنهایت" },
	{ "Rankine", "رانکین" },
	{ "Threaded rendering", "رندر چندنخی" },
	{ "Decorations", "تزئینات" },
	{ "Saves pressure and velocity as well as other usefull setting, but takes up more space", "فشار و سرعت و تنظیمات مفید دیگر را هم ذخیره می‌کند، اما فضای بیشتری می‌گیرد" },
	{ "Always on", "همیشه روشن" },
	{ "Always off", "همیشه خاموش" },
	{ "Autosave every 5 minutes", "ذخیرهٔ خودکار هر ۵ دقیقه" },
	{ "Only when you're online", "فقط وقتی آنلاین هستید" },
	{ "Changes deco effects from an additive blend to a multiplicative one. If you're making bright, glow-in-the-dark text on a dark background, this setting might be useful to you", "افکت تزئین را از ترکیب جمعی به ضربی تغییر می‌دهد. برای متن درخشان روی پس‌زمینه تیره مفید است" },
	{ "Only takes effect upon loading saves and will also be saved into saves", "فقط هنگام بارگذاری ذخیره‌ها اثر می‌کند و داخل ذخیره هم ذخیره می‌شود" },
	{ "Adds an icon in the top right corner of saves uploaded by verified users, for quickly telling whether a save might be of higher quality. May require restart to see changes", "برای ذخیره‌های کاربران تأییدشده یک نشانه در گوشه بالا-راست نشان می‌دهد. ممکن است نیاز به راه‌اندازی مجدد باشد" },
	{ "Vsync", "همگام‌سازی عمودی" },
	{ "Show avater", "نمایش آواتار" },
	{ "Fullscreen", "تمام‌صفحه" },
	{ "Alt fullscreen", "تمام‌صفحه جایگزین" },
	{ "Force integer scaling", "اجبار مقیاس صحیح" },
	{ "Allow window resizing", "اجازه تغییر اندازه پنجره" },
	{ "Fast quit", "خروج سریع" },
	{ "Global quit", "خروج سراسری" },
	{ "Redirect STDOUT and STDERR streams for all platforms", "هدایت خروجی‌های STDOUT و STDERR در همهٔ سکوها" },
	{ "Updates", "به‌روزرسانی‌ها" },
	{ "Mimic shader effects on systems that don't support them. Not recommended on capable PCs except for testing", "شبیه‌سازی افکت‌های سایه‌زن روی سامانه‌های بدون پشتیبانی. روی رایانه‌های توانمند توصیه نمی‌شود" },
	{ "Momentum scroll", "پیمایش مومنتومی" },
	{ "Draw limit (ticks)", "محدودیت رسم (تیک)" },
	{ "FPS limit (frames)", "محدودیت نرخ فریم" },
	{ "Follow display", "پیروی از نمایشگر" },
	{ "Uncapped", "بدون محدودیت" },
};

AppLocale GetAppLocale()
{
	return g_locale;
}

void SetAppLocale(AppLocale locale)
{
	g_locale = locale;
	GlobalPrefs::Ref().Set("Locale", int(locale));
}

String tr(String const &en, String const &fa)
{
	return (g_locale == AppLocale::Farsi) ? fa : en;
}

String trLookup(String const &en)
{
	if (g_locale != AppLocale::Farsi) return en;
	auto it = faMap.find(en);
	if (it != faMap.end()) return it->second;
	return en;
}

bool IsAppRTL()
{
	return g_locale == AppLocale::Farsi;
}

static bool isArabicChar(String::value_type c)
{
	return (c >= 0x0600 && c <= 0x06FF) || (c >= 0x0750 && c <= 0x077F) ||
	       (c >= 0x08A0 && c <= 0x08FF) || (c >= 0xFB50 && c <= 0xFDFF) ||
	       (c >= 0xFE70 && c <= 0xFEFF) || c == 0x200C || c == 0x200D;
}

static bool isStrongRTL(String::value_type c)
{
	return (c >= 0x0590 && c <= 0x08FF) || (c >= 0xFB1D && c <= 0xFDFF) || (c >= 0xFE70 && c <= 0xFEFF);
}

static bool isArabicLetter(String::value_type c)
{
	return (c >= 0x0600 && c <= 0x06FF) || (c >= 0x0750 && c <= 0x077F) || (c >= 0x08A0 && c <= 0x08FF) ||
	       (c >= 0xFB50 && c <= 0xFDFF) || (c >= 0xFE70 && c <= 0xFEFF);
}

struct ArabicForm { String::value_type iso, fin, ini, med; bool joinsPrev; bool joinsNext; };

static ArabicForm arabicForm(String::value_type c)
{
	switch (c)
	{
	case 0x0621: return {0xFE80,0xFE80,0xFE80,0xFE80,false,false}; // HAMZA
	case 0x0622: return {0xFE81,0xFE82,0xFE81,0xFE82,false,true};  // ALEF MADDA
	case 0x0623: return {0xFE83,0xFE84,0xFE83,0xFE84,false,true};
	case 0x0624: return {0xFE85,0xFE86,0xFE85,0xFE86,false,true}; // WAW HAMZA
	case 0x0625: return {0xFE87,0xFE88,0xFE87,0xFE88,false,true};
	case 0x0626: return {0xFE89,0xFE8A,0xFE8B,0xFE8C,true,true};  // YEH HAMZA
	case 0x0627: return {0xFE8D,0xFE8E,0xFE8D,0xFE8E,false,true};  // ALEF
	case 0x0628: return {0xFE8F,0xFE90,0xFE91,0xFE92,true,true};   // BEH
	case 0x0629: return {0xFE93,0xFE94,0xFE93,0xFE94,false,true};  // TEH MARBUTA
	case 0x062A: return {0xFE95,0xFE96,0xFE97,0xFE98,true,true};   // TEH
	case 0x062B: return {0xFE99,0xFE9A,0xFE9B,0xFE9C,true,true};
	case 0x062C: return {0xFE9D,0xFE9E,0xFE9F,0xFEA0,true,true};
	case 0x062D: return {0xFEA1,0xFEA2,0xFEA3,0xFEA4,true,true};
	case 0x062E: return {0xFEA5,0xFEA6,0xFEA7,0xFEA8,true,true};
	case 0x062F: return {0xFEA9,0xFEAA,0xFEA9,0xFEAA,false,true}; // DAL
	case 0x0630: return {0xFEAB,0xFEAC,0xFEAB,0xFEAC,false,true};
	case 0x0631: return {0xFEAD,0xFEAE,0xFEAD,0xFEAE,false,true}; // REH
	case 0x0632: return {0xFEAF,0xFEB0,0xFEAF,0xFEB0,false,true}; // ZAIN
	case 0x0633: return {0xFEB1,0xFEB2,0xFEB3,0xFEB4,true,true};
	case 0x0634: return {0xFEB5,0xFEB6,0xFEB7,0xFEB8,true,true};
	case 0x0635: return {0xFEB9,0xFEBA,0xFEBB,0xFEBC,true,true};
	case 0x0636: return {0xFEBD,0xFEBE,0xFEBF,0xFEC0,true,true};
	case 0x0637: return {0xFEC1,0xFEC2,0xFEC3,0xFEC4,true,true};
	case 0x0638: return {0xFEC5,0xFEC6,0xFEC7,0xFEC8,true,true};
	case 0x0639: return {0xFEC9,0xFECA,0xFECB,0xFECC,true,true};
	case 0x063A: return {0xFECD,0xFECE,0xFECF,0xFED0,true,true};
	case 0x0641: return {0xFED1,0xFED2,0xFED3,0xFED4,true,true};
	case 0x0642: return {0xFED5,0xFED6,0xFED7,0xFED8,true,true};
	case 0x0643: return {0xFED9,0xFEDA,0xFEDB,0xFEDC,true,true};
	case 0x0644: return {0xFEDD,0xFEDE,0xFEDD,0xFEDE,false,true}; // LAM
	case 0x0645: return {0xFEE1,0xFEE2,0xFEE3,0xFEE4,true,true};
	case 0x0646: return {0xFEE5,0xFEE6,0xFEE7,0xFEE8,true,true};
	case 0x0647: return {0xFEE9,0xFEEA,0xFEEB,0xFEEC,true,true}; // HEH
	case 0x0648: return {0xFEED,0xFEEE,0xFEED,0xFEEE,false,true}; // WAW
	case 0x0649: return {0xFEEF,0xFEF0,0xFEEF,0xFEF0,false,true}; // ALEF MAKSURA
	case 0x064A: return {0xFEF1,0xFEF2,0xFEF3,0xFEF4,true,true};  // YEH
	case 0x067E: return {0xFB56,0xFB57,0xFB58,0xFB59,true,true};  // PEH
	case 0x0686: return {0xFB7A,0xFB7B,0xFB7C,0xFB7D,true,true};  // TCHEH
	case 0x0698: return {0xFB8A,0xFB8B,0xFB8A,0xFB8B,false,true}; // JEH
	case 0x06A9: return {0xFB8E,0xFB8F,0xFB90,0xFB91,true,true};  // KEHEH
	case 0x06AF: return {0xFB92,0xFB93,0xFB94,0xFB95,true,true};  // GAF
	case 0x06CC: return {0xFBFC,0xFBFD,0xFBFE,0xFBFF,true,true};  // FARSI YEH
	case 0x06BE: return {0xFEE9,0xFEEA,0xFEEB,0xFEEC,true,true};  // HEH DOACHASHMEE (approx)
	case 0x200C: return {0x200C,0x200C,0x200C,0x200C,false,false}; // ZWNJ
	case 0x200D: return {0x200D,0x200D,0x200D,0x200D,true,true};  // ZWJ
	default: return {c,c,c,c,false,false};
	}
}

static bool canJoinPrev(String::value_type c)
{
	if (!isArabicLetter(c) && c != 0x200D) return false;
	return arabicForm(c).joinsPrev;
}
static bool canJoinNext(String::value_type c)
{
	if (!isArabicLetter(c) && c != 0x200D) return false;
	return arabicForm(c).joinsNext;
}

String ShapeArabic(String const &text)
{
	String out = text;
	auto n = out.size();
	// handle LAM+ALEF ligatures and shaping
	for (size_t i = 0; i < n; i++)
	{
		auto c = out[i];
		if (!isArabicLetter(c) && c != 0x200C && c != 0x200D) continue;
		// LAM + ALEF
		if (c == 0x0644 && i + 1 < n)
		{
			auto next = out[i+1];
			String::value_type ligIso = 0, ligFin = 0;
			if (next == 0x0627) { ligIso = 0xFEFB; ligFin = 0xFEFC; }
			else if (next == 0x0622) { ligIso = 0xFEF5; ligFin = 0xFEF6; }
			else if (next == 0x0623) { ligIso = 0xFEF7; ligFin = 0xFEF8; }
			else if (next == 0x0625) { ligIso = 0xFEF9; ligFin = 0xFEFA; }
			if (ligIso)
			{
				// determine if lam connects to prev
				bool prevJoin = false;
				if (i > 0) prevJoin = canJoinNext(out[i-1]) && canJoinPrev(c);
				out[i] = prevJoin ? ligFin : ligIso;
				out[i+1] = 0x200C; // placeholder, removed later
				i++;
				continue;
			}
		}
		ArabicForm f = arabicForm(c);
		bool prevJoin = false, nextJoin = false;
		// find prev non-ZWNJ? (ZWNJ breaks)
		if (i > 0)
		{
			auto p = out[i-1];
			if (p != 0x200C) prevJoin = canJoinNext(p) && f.joinsPrev;
		}
		// find next
		if (i + 1 < n)
		{
			auto nx = out[i+1];
			// skip placeholder
			if (nx == 0x200C && i + 2 < n) { /* keep nextJoin false */ }
			else if (nx != 0x200C) nextJoin = canJoinPrev(nx) && f.joinsNext;
		}
		String::value_type shaped = c;
		if (prevJoin && nextJoin) shaped = f.med;
		else if (prevJoin) shaped = f.fin;
		else if (nextJoin) shaped = f.ini;
		else shaped = f.iso;
		out[i] = shaped;
	}
	// remove ZWNJ placeholders we inserted (keep real ZWNJ? ours were only ligature placeholders after lam-alef)
	String cleaned;
	cleaned.reserve(out.size());
	for (size_t i = 0; i < out.size(); i++)
	{
		// skip ZWNJ that was inserted as ligature placeholder: original was alef forms; we can detect by looking back
		if (out[i] == 0x200C)
		{
			// if previous was a lam-alef ligature, skip
			if (i > 0 && (out[i-1] == 0xFEFB || out[i-1] == 0xFEFC || out[i-1] == 0xFEF5 || out[i-1] == 0xFEF6 || out[i-1] == 0xFEF7 || out[i-1] == 0xFEF8 || out[i-1] == 0xFEF9 || out[i-1] == 0xFEFA))
				continue;
			// keep real ZWNJ? but easier skip; real zwnj rare in our UI
			continue;
		}
		cleaned.push_back(out[i]);
	}
	return cleaned;
}

static bool isNeutral(String::value_type c)
{
	return c == ' ' || c == '(' || c == ')' || c == '[' || c == ']' || c == '{' || c == '}' ||
	       c == '-' || c == ':' || c == '.' || c == ',' || c == '/' || c == '\\' || c == '+' ||
	       c == '<' || c == '>' || c == '"' || c == '\'' || c == '!' || c == '?' || c == '\t';
}

static String mirrorBrackets(String const &s)
{
	String out = s;
	for (auto &c : out)
	{
		switch (c)
		{
		case '(': c = ')'; break;
		case ')': c = '('; break;
		case '[': c = ']'; break;
		case ']': c = '['; break;
		case '{': c = '}'; break;
		case '}': c = '{'; break;
		case '<': c = '>'; break;
		case '>': c = '<'; break;
		}
	}
	return out;
}

// Simple bidi for a single line: reorder runs so RTL text displays correctly in LTR renderer
static String BidiLine(String const &line)
{
	bool hasRTL = false;
	for (auto c : line) if (isStrongRTL(c)) { hasRTL = true; break; }
	if (!hasRTL) return line;

	struct Atom { String text; bool visible; bool strongRTL; bool latin; bool neutral; };
	std::vector<Atom> atoms;
	for (size_t i = 0; i < line.size(); )
	{
		auto c = line[i];
		// preserve control sequences as atomic invisible tokens
		if (c == '\x0F')
		{
			String t; t.push_back(c);
			for (int k=0; k<3 && i+1 < line.size(); k++) { t.push_back(line[++i]); }
			i++;
			atoms.push_back({t,false,false,false,false});
			continue;
		}
		if (c == '\b')
		{
			String t; t.push_back(c);
			if (i+1 < line.size()) { t.push_back(line[++i]); }
			i++;
			atoms.push_back({t,false,false,false,false});
			continue;
		}
		if (c == '\x0E' || c == '\x01')
		{
			String t; t.push_back(c); i++;
			atoms.push_back({t,false,false,false,false});
			continue;
		}
		bool rtl = isStrongRTL(c);
		bool lat = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
		bool neu = !rtl && !lat;
		String t; t.push_back(c);
		atoms.push_back({t,true,rtl,lat,neu});
		i++;
	}

	// determine base direction from first strong char
	bool baseRTL = true; // Persian UI base

	// Build visual order: split into runs (RTL/Latin/Neutral) over visible atoms
	struct Run { std::vector<int> idx; bool rtl; };
	std::vector<Run> runs;
	size_t i = 0;
	while (i < atoms.size())
	{
		if (!atoms[i].visible) { Run r; r.rtl=false; r.idx.push_back((int)i); runs.push_back(r); i++; continue; }
		if (atoms[i].latin)
		{
			Run r; r.rtl=false;
			while (i < atoms.size())
			{
				if (!atoms[i].visible) { r.idx.push_back((int)i); i++; continue; }
				if (atoms[i].strongRTL) break;
				if (atoms[i].latin || atoms[i].neutral)
				{
					// if neutral followed by RTL, break before neutral
					if (atoms[i].neutral)
					{
						size_t j=i; while (j<atoms.size() && atoms[j].visible && atoms[j].neutral) j++;
						if (j<atoms.size() && atoms[j].visible && atoms[j].strongRTL) break;
					}
					r.idx.push_back((int)i); i++;
				}
				else break;
			}
			runs.push_back(r);
		}
		else
		{
			Run r; r.rtl=true;
			while (i < atoms.size())
			{
				if (!atoms[i].visible) { r.idx.push_back((int)i); i++; continue; }
				if (atoms[i].latin) break;
				if (atoms[i].strongRTL || atoms[i].neutral) { r.idx.push_back((int)i); i++; }
				else break;
			}
			runs.push_back(r);
		}
	}

	String out;
	for (int r = (int)runs.size()-1; r >= 0; r--)
	{
		auto &run = runs[r];
		if (run.rtl)
		{
			// reverse only visible atoms, keep control atoms in place relative? simpler: reverse whole run
			for (int k=(int)run.idx.size()-1; k>=0; k--)
			{
				auto &a = atoms[run.idx[k]];
				if (a.visible)
					out += mirrorBrackets(a.text);
				else
					out += a.text;
			}
		}
		else
		{
			for (auto idx : run.idx) out += atoms[idx].text;
		}
	}
	(void)baseRTL;
	return out;
}

String PrepareText(String const &text, bool rtl)
{
	if (!rtl)
	{
		// still shape if contains arabic
		bool hasAr=false; for(auto c:text) if(isArabicLetter(c)){hasAr=true;break;}
		if(!hasAr) return text;
		return ShapeArabic(text);
	}
	// split lines
	String shaped = ShapeArabic(text);
	String out;
	String line;
	for (size_t i=0;i<shaped.size();i++)
	{
		if (shaped[i] == '\n') { out += BidiLine(line); out += '\n'; line.clear(); }
		else line.push_back(shaped[i]);
	}
	out += BidiLine(line);
	return out;
}
