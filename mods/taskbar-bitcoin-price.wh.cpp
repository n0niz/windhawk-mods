// ==WindhawkMod==
// @id              taskbar-bitcoin-price
// @name            Taskbar Bitcoin Price
// @description     Shows the live Bitcoin price and 24h change on the taskbar
// @version         1.0.0
// @author          David Kiefner
// @github          https://github.com/kiefnerdavid
// @include         explorer.exe
// @architecture    x86-64
// @architecture    arm64
// @compilerOptions -lgdiplus -lwinhttp -lshell32 -lshlwapi -lgdi32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Bitcoin Price

Draws a live Bitcoin price on the Windows taskbar. Works on Windows 10 and
Windows 11 (including 22H2+ / 23H2 / 24H2), because it does not touch the
clock or any private taskbar internals — it paints its own transparent,
per-pixel alpha-blended overlay window as a child of the taskbar. That means
it hides and slides with the taskbar automatically, follows per-monitor DPI,
and clicks on the empty space around the text still reach the taskbar
underneath.

## Everything is adjustable

**What is shown** — a free-form format string with placeholders:

| Placeholder    | Meaning                                    |
| -------------- | ------------------------------------------ |
| `{price}`      | price, grouped, with your decimal count    |
| `{sym}`        | currency symbol (`$`, `€`, `£`, …)         |
| `{cur}`        | currency code (`USD`, `EUR`, …)            |
| `{change}`     | 24h change in percent, signed              |
| `{changeAbs}`  | 24h change in percent, unsigned            |
| `{sign}`       | `+` / `-` / empty                          |
| `{arrow}`      | `▲` / `▼` / `–`                            |
| `{sats}`       | sats per unit of currency                  |
| `{updated}`    | time of the last successful fetch          |

Defaults to `₿ {sym}{price} {arrow}{changeAbs}%`.

**How it is attached** — *Overlay mode* `child` (the default) parents the
overlay to the taskbar, so it inherits auto-hide, per-monitor placement and
z-order for free. If your Windows build composites the taskbar in a way that
swallows it, switch to `topmost`: a free-floating always-on-top window that
tracks the taskbar's rectangle instead. Same look, different plumbing.

**Where it is shown** — anchor to the left edge, the centre, the right edge,
or (Windows 10) automatically just left of the tray clock, plus a pixel
offset, a fixed or auto width, and a vertical nudge. Optionally mirrored onto
secondary-monitor taskbars.

**Where the data comes from** — CoinGecko, Coinbase, Binance, Bitstamp, or a
completely custom URL with your own JSON paths for the price and the change.
Currency, symbol/pair and refresh interval are all settings.

**How it looks** — font family, size, bold, text colour, background colour
(`#00000000` = fully transparent), an optional shadow, and colouring the text
green/red by the direction of the 24h change. Leave *Font family* on `auto`
and *Font size* on `0` and the overlay simply uses whatever font Windows is
set to, so it sits next to the clock looking like it belongs there.

**Bitcoin mark** — optionally draw the logo to the left of the price: `mark`
for the orange coin alone, `logo` for the coin plus the *bitcoin* wordmark set
in your chosen font. Both are drawn as vectors, not bitmaps, so they stay
crisp at any DPI and recolour with the *Coin colour* setting. Turning this on
means you'll want to drop the leading ₿ from *Text format*.

## Interaction

* **Left click** — opens the configured URL (a chart page, by default).
* **Right click** — forces an immediate refresh.
* Fully transparent pixels are click-through, so the taskbar keeps working.

## Custom data source

Set *Data source* to `custom`, then give a URL and dot-separated JSON paths.
Array elements are addressed by index. Both numbers and numeric strings are
accepted. For example, for `{"result":{"XXBTZEUR":{"c":["61234.5","0.01"]}}}`
the price path is `result.XXBTZEUR.c.0`.

If a path cannot be resolved, the taskbar shows the reason instead of a price,
so a wrong path is easy to spot.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Source: coingecko
  $name: Data source
  $description: Where the price is fetched from. Use "custom" for any other API.
  $options:
  - coingecko: CoinGecko — price + 24h change (any currency)
  - coinbase: Coinbase — price only (any currency)
  - binance: Binance — price + 24h change (USDT pairs)
  - bitstamp: Bitstamp — price + 24h change (usd/eur/gbp)
  - custom: Custom URL
- Currency: usd
  $name: Currency
  $description: >-
    Lowercase currency code for CoinGecko / Coinbase / Bitstamp, e.g. usd, eur,
    gbp, chf. Ignored for Binance and custom sources.
- BinanceSymbol: BTCUSDT
  $name: Binance symbol
  $description: Only used when the data source is Binance.
- CustomUrl: ""
  $name: Custom URL
  $description: Only used when the data source is "custom".
- CustomPricePath: ""
  $name: Custom JSON path — price
  $description: 'Dot separated, e.g. data.amount or result.XXBTZEUR.c.0'
- CustomChangePath: ""
  $name: Custom JSON path — 24h change (%)
  $description: Leave empty if the API does not provide it.
- RefreshSeconds: 60
  $name: Refresh interval (seconds)
  $description: Minimum 10. Be considerate of free API rate limits.
- Format: "₿ {sym}{price} {arrow}{changeAbs}%"
  $name: Text format
  $description: >-
    Placeholders: {price} {sym} {cur} {change} {changeAbs} {sign} {arrow}
    {sats} {updated}
- Decimals: 0
  $name: Price decimals
- ChangeDecimals: 2
  $name: Change decimals
- ThousandsSeparator: auto
  $name: Thousands separator
  $description: '"auto" follows your Windows locale. Use "none" for no grouping.'
- OverlayMode: child
  $name: Overlay mode
  $description: >-
    "child" draws inside the taskbar and hides/slides with it — try this first.
    Switch to "topmost" if nothing appears on your Windows build.
  $options:
  - child: Child window of the taskbar (recommended)
  - topmost: Free-floating topmost window
- Anchor: right
  $name: Position
  $options:
  - right: Right edge of the taskbar
  - leftOfClock: Left of the clock (auto-detected on Windows 10, else right edge)
  - center: Centre of the taskbar
  - left: Left edge of the taskbar
- OffsetX: 220
  $name: Horizontal offset (px)
  $description: >-
    Distance from the chosen anchor, in pixels at 100% scaling. For the right
    anchor, increase this to move further left, past the clock and tray icons.
- OffsetY: 0
  $name: Vertical offset (px)
- Width: 0
  $name: Width (px)
  $description: 0 = fit the text automatically.
- BrandMark: none
  $name: Bitcoin mark
  $description: >-
    Draws the Bitcoin logo to the left of the price, in the selected font.
    When you turn this on, drop the leading ₿ from "Text format" so you don't
    get both.
  $options:
  - none: None — text only
  - mark: Coin only — ₿ in an orange disc
  - logo: Full logo — coin plus the "bitcoin" wordmark
- BrandColor: "#F7931A"
  $name: Coin colour
  $description: '#RRGGBB or #AARRGGBB. The official orange is #F7931A.'
- FontFamily: auto
  $name: Font family
  $description: >-
    "auto" uses the font Windows itself is set to — the same face the taskbar
    clock uses. Or name one, e.g. Segoe UI Variable Display. Falls back to
    Segoe UI, then the system sans-serif.
- FontSize: 0
  $name: Font size (px at 100% scaling)
  $description: 0 follows the Windows UI font size.
- Bold: false
  $name: Bold
- TextColor: "#FFFFFF"
  $name: Text colour
  $description: '#RRGGBB or #AARRGGBB'
- ColorByChange: true
  $name: Colour the text by the 24h direction
- UpColor: "#4ADE80"
  $name: Colour when up
- DownColor: "#F87171"
  $name: Colour when down
- BackgroundColor: "#00000000"
  $name: Background colour
  $description: '#AARRGGBB. The default is fully transparent.'
- Shadow: true
  $name: Text shadow
  $description: Improves legibility on light taskbars.
- ClickUrl: https://www.coingecko.com/en/coins/bitcoin
  $name: URL opened on left click
  $description: Leave empty to make the whole overlay click-through.
- SecondaryTaskbars: true
  $name: Show on secondary-monitor taskbars
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

// GDI+ headers need min/max. If windows.h was included without NOMINMAX the
// macros are already there; otherwise pull in the std versions.
#if !defined(min)
using std::min;
using std::max;
#endif

#include <objidl.h>
// clang-format off
#include <gdiplus.h>
// clang-format on
#include <shellapi.h>
#include <winhttp.h>

// mingw-w64 defines the pixel formats as macros; the Microsoft SDK puts them
// in the Gdiplus namespace. Work with either.
#ifndef PixelFormat32bppPARGB
using Gdiplus::PixelFormat32bppPARGB;
#endif

// =============================================================================
// Settings
// =============================================================================

enum class SourceKind { CoinGecko, Coinbase, Binance, Bitstamp, Custom };
enum class AnchorKind { Right, LeftOfClock, Center, Left };
enum class OverlayMode { Child, Topmost };
enum class BrandMarkKind { None, Mark, Logo };

struct Settings {
    SourceKind source = SourceKind::CoinGecko;
    std::wstring currency = L"usd";
    std::wstring binanceSymbol = L"BTCUSDT";
    std::wstring customUrl;
    std::string customPricePath;
    std::string customChangePath;
    int refreshSeconds = 60;

    std::wstring format = L"₿ {sym}{price} {arrow}{changeAbs}%";
    int decimals = 0;
    int changeDecimals = 2;
    std::wstring thousandsSeparator = L"auto";

    OverlayMode overlayMode = OverlayMode::Child;
    AnchorKind anchor = AnchorKind::Right;
    int offsetX = 220;
    int offsetY = 0;
    int width = 0;

    std::wstring fontFamily = L"Segoe UI";
    int fontSize = 12;
    bool bold = false;

    BrandMarkKind brandMark = BrandMarkKind::None;
    Gdiplus::ARGB brandColor = 0xFFF7931A;

    Gdiplus::ARGB textColor = 0xFFFFFFFF;
    bool colorByChange = true;
    Gdiplus::ARGB upColor = 0xFF4ADE80;
    Gdiplus::ARGB downColor = 0xFFF87171;
    Gdiplus::ARGB backgroundColor = 0x00000000;
    bool shadow = true;

    std::wstring clickUrl;
    bool secondaryTaskbars = true;
};

static Settings g_settings;
static std::mutex g_settingsMutex;

struct PriceData {
    bool valid = false;
    double price = 0.0;
    bool hasChange = false;
    double change = 0.0;
    std::wstring updated;
    std::wstring error = L"…";
};

static PriceData g_price;
static std::mutex g_priceMutex;

static HANDLE g_stopEvent = nullptr;
static HANDLE g_refreshEvent = nullptr;
static HANDLE g_uiThread = nullptr;
static HANDLE g_fetchThread = nullptr;
static DWORD g_uiThreadId = 0;
static std::atomic<bool> g_uninitializing{false};

#define WM_APP_PRICE_UPDATED (WM_APP + 1)
#define WM_APP_SETTINGS_CHANGED (WM_APP + 2)

static UINT_PTR g_layoutTimer = 0;

// =============================================================================
// Small helpers
// =============================================================================

static std::wstring GetStringSetting(PCWSTR name) {
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring result = value ? value : L"";
    Wh_FreeStringSetting(value);
    return result;
}

static std::string ToUtf8(const std::wstring& s) {
    if (s.empty()) {
        return {};
    }
    int size = WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr,
                                   0, nullptr, nullptr);
    std::string result(size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), result.data(),
                        size, nullptr, nullptr);
    return result;
}

static std::wstring FromUtf8(const std::string& s) {
    if (s.empty()) {
        return {};
    }
    int size =
        MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
    std::wstring result(size, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), result.data(),
                        size);
    return result;
}

static std::wstring ToLower(std::wstring s) {
    for (auto& c : s) {
        c = (wchar_t)towlower(c);
    }
    return s;
}

static std::wstring ToUpper(std::wstring s) {
    for (auto& c : s) {
        c = (wchar_t)towupper(c);
    }
    return s;
}

// Accepts #RGB is not supported; #RRGGBB and #AARRGGBB are.
static Gdiplus::ARGB ParseColor(const std::wstring& text,
                                Gdiplus::ARGB fallback) {
    std::wstring s = text;
    if (!s.empty() && s[0] == L'#') {
        s.erase(0, 1);
    }
    if (s.size() != 6 && s.size() != 8) {
        return fallback;
    }
    wchar_t* end = nullptr;
    unsigned long long value = wcstoull(s.c_str(), &end, 16);
    if (end != s.c_str() + s.size()) {
        return fallback;
    }
    if (s.size() == 6) {
        value |= 0xFF000000ull;
    }
    return (Gdiplus::ARGB)value;
}

static std::wstring CurrencySymbol(const std::wstring& code) {
    std::wstring c = ToLower(code);
    if (c == L"usd" || c == L"cad" || c == L"aud" || c == L"nzd" ||
        c == L"usdt" || c == L"usdc") {
        return L"$";
    }
    if (c == L"eur") {
        return L"€";
    }
    if (c == L"gbp") {
        return L"£";
    }
    if (c == L"jpy" || c == L"cny") {
        return L"¥";
    }
    if (c == L"chf") {
        return L"CHF ";
    }
    return ToUpper(code) + L" ";
}

// The face and size Windows itself is using for UI text — the same font the
// taskbar clock is drawn with. Reported at 96 dpi so the caller can scale it
// per monitor like every other measurement in this mod.
static void ResolveSystemFont(std::wstring* face, int* sizePx) {
    NONCLIENTMETRICSW metrics{};
    metrics.cbSize = sizeof(metrics);

    BOOL ok = FALSE;
    if (HMODULE user32 = GetModuleHandle(L"user32.dll")) {
        using SystemParametersInfoForDpi_t = BOOL(WINAPI*)(UINT, UINT, PVOID,
                                                           UINT, UINT);
        auto forDpi = (SystemParametersInfoForDpi_t)GetProcAddress(
            user32, "SystemParametersInfoForDpi");
        if (forDpi) {
            ok = forDpi(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0,
                        96);
        }
    }
    if (!ok) {
        ok = SystemParametersInfo(SPI_GETNONCLIENTMETRICS, sizeof(metrics),
                                  &metrics, 0);
    }
    if (!ok) {
        return;
    }

    if (metrics.lfMessageFont.lfFaceName[0]) {
        *face = metrics.lfMessageFont.lfFaceName;
    }
    LONG lfHeight = metrics.lfMessageFont.lfHeight;
    if (lfHeight != 0) {
        *sizePx = (int)(lfHeight < 0 ? -lfHeight : lfHeight);
    }
}

static std::wstring LocaleThousandsSeparator() {
    wchar_t buffer[8] = L",";
    if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_STHOUSAND, buffer,
                        ARRAYSIZE(buffer)) == 0) {
        return L",";
    }
    return buffer;
}

static std::wstring LocaleDecimalSeparator() {
    wchar_t buffer[8] = L".";
    if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_SDECIMAL, buffer,
                        ARRAYSIZE(buffer)) == 0) {
        return L".";
    }
    return buffer;
}

static std::wstring FormatNumber(double value,
                                 int decimals,
                                 const std::wstring& groupSeparator) {
    decimals = max(0, min(8, decimals));

    wchar_t raw[64];
    swprintf_s(raw, L"%.*f", decimals, value);

    std::wstring text = raw;
    bool negative = !text.empty() && text[0] == L'-';
    if (negative) {
        text.erase(0, 1);
    }

    std::wstring intPart = text;
    std::wstring fracPart;
    size_t dot = text.find(L'.');
    if (dot != std::wstring::npos) {
        intPart = text.substr(0, dot);
        fracPart = text.substr(dot + 1);
    }

    if (!groupSeparator.empty() && intPart.size() > 3) {
        std::wstring grouped;
        int count = 0;
        for (size_t i = intPart.size(); i-- > 0;) {
            grouped.insert(grouped.begin(), intPart[i]);
            if (++count % 3 == 0 && i != 0) {
                grouped.insert(0, groupSeparator);
            }
        }
        intPart = grouped;
    }

    std::wstring result = intPart;
    if (!fracPart.empty()) {
        result += LocaleDecimalSeparator() + fracPart;
    }
    if (negative) {
        result.insert(0, L"-");
    }
    return result;
}

// =============================================================================
// Minimal JSON parser (enough for REST price APIs)
// =============================================================================

namespace mjson {

struct Value;
using Object = std::map<std::string, Value>;
using Array = std::vector<Value>;

struct Value {
    enum class Type { Null, Bool, Number, String, Object, Array };

    Type type = Type::Null;
    bool boolean = false;
    double number = 0.0;
    std::string string;
    std::shared_ptr<Object> object;
    std::shared_ptr<Array> array;
};

class Parser {
   public:
    // By value on purpose: a reference member would dangle if a caller ever
    // constructed the parser from a temporary.
    explicit Parser(std::string text) : m_text(std::move(text)) {}

    bool Parse(Value* out) {
        SkipWhitespace();
        if (!ParseValue(out)) {
            return false;
        }
        SkipWhitespace();
        return true;
    }

   private:
    void SkipWhitespace() {
        while (m_pos < m_text.size() &&
               (m_text[m_pos] == ' ' || m_text[m_pos] == '\t' ||
                m_text[m_pos] == '\r' || m_text[m_pos] == '\n')) {
            m_pos++;
        }
    }

    bool Literal(const char* literal) {
        size_t length = strlen(literal);
        if (m_text.compare(m_pos, length, literal) != 0) {
            return false;
        }
        m_pos += length;
        return true;
    }

    bool ParseString(std::string* out) {
        if (m_pos >= m_text.size() || m_text[m_pos] != '"') {
            return false;
        }
        m_pos++;
        out->clear();
        while (m_pos < m_text.size()) {
            char c = m_text[m_pos++];
            if (c == '"') {
                return true;
            }
            if (c != '\\') {
                out->push_back(c);
                continue;
            }
            if (m_pos >= m_text.size()) {
                return false;
            }
            char escape = m_text[m_pos++];
            switch (escape) {
                case '"':
                    out->push_back('"');
                    break;
                case '\\':
                    out->push_back('\\');
                    break;
                case '/':
                    out->push_back('/');
                    break;
                case 'b':
                    out->push_back('\b');
                    break;
                case 'f':
                    out->push_back('\f');
                    break;
                case 'n':
                    out->push_back('\n');
                    break;
                case 'r':
                    out->push_back('\r');
                    break;
                case 't':
                    out->push_back('\t');
                    break;
                case 'u': {
                    if (m_pos + 4 > m_text.size()) {
                        return false;
                    }
                    unsigned int code = 0;
                    for (int i = 0; i < 4; i++) {
                        char h = m_text[m_pos + i];
                        code <<= 4;
                        if (h >= '0' && h <= '9') {
                            code |= (unsigned)(h - '0');
                        } else if (h >= 'a' && h <= 'f') {
                            code |= (unsigned)(h - 'a' + 10);
                        } else if (h >= 'A' && h <= 'F') {
                            code |= (unsigned)(h - 'A' + 10);
                        } else {
                            return false;
                        }
                    }
                    m_pos += 4;
                    // Encode as UTF-8; surrogate pairs are not needed for the
                    // numeric payloads this mod reads.
                    if (code < 0x80) {
                        out->push_back((char)code);
                    } else if (code < 0x800) {
                        out->push_back((char)(0xC0 | (code >> 6)));
                        out->push_back((char)(0x80 | (code & 0x3F)));
                    } else {
                        out->push_back((char)(0xE0 | (code >> 12)));
                        out->push_back((char)(0x80 | ((code >> 6) & 0x3F)));
                        out->push_back((char)(0x80 | (code & 0x3F)));
                    }
                    break;
                }
                default:
                    return false;
            }
        }
        return false;
    }

    bool ParseValue(Value* out) {
        SkipWhitespace();
        if (m_pos >= m_text.size()) {
            return false;
        }
        char c = m_text[m_pos];
        if (c == '{') {
            m_pos++;
            out->type = Value::Type::Object;
            out->object = std::make_shared<Object>();
            SkipWhitespace();
            if (m_pos < m_text.size() && m_text[m_pos] == '}') {
                m_pos++;
                return true;
            }
            for (;;) {
                SkipWhitespace();
                std::string key;
                if (!ParseString(&key)) {
                    return false;
                }
                SkipWhitespace();
                if (m_pos >= m_text.size() || m_text[m_pos] != ':') {
                    return false;
                }
                m_pos++;
                Value child;
                if (!ParseValue(&child)) {
                    return false;
                }
                (*out->object)[key] = std::move(child);
                SkipWhitespace();
                if (m_pos < m_text.size() && m_text[m_pos] == ',') {
                    m_pos++;
                    continue;
                }
                if (m_pos < m_text.size() && m_text[m_pos] == '}') {
                    m_pos++;
                    return true;
                }
                return false;
            }
        }
        if (c == '[') {
            m_pos++;
            out->type = Value::Type::Array;
            out->array = std::make_shared<Array>();
            SkipWhitespace();
            if (m_pos < m_text.size() && m_text[m_pos] == ']') {
                m_pos++;
                return true;
            }
            for (;;) {
                Value child;
                if (!ParseValue(&child)) {
                    return false;
                }
                out->array->push_back(std::move(child));
                SkipWhitespace();
                if (m_pos < m_text.size() && m_text[m_pos] == ',') {
                    m_pos++;
                    continue;
                }
                if (m_pos < m_text.size() && m_text[m_pos] == ']') {
                    m_pos++;
                    return true;
                }
                return false;
            }
        }
        if (c == '"') {
            out->type = Value::Type::String;
            return ParseString(&out->string);
        }
        if (Literal("true")) {
            out->type = Value::Type::Bool;
            out->boolean = true;
            return true;
        }
        if (Literal("false")) {
            out->type = Value::Type::Bool;
            out->boolean = false;
            return true;
        }
        if (Literal("null")) {
            out->type = Value::Type::Null;
            return true;
        }

        const char* start = m_text.c_str() + m_pos;
        char* end = nullptr;
        double parsed = strtod(start, &end);
        if (end == start) {
            return false;
        }
        m_pos += (size_t)(end - start);
        out->type = Value::Type::Number;
        out->number = parsed;
        return true;
    }

    std::string m_text;
    size_t m_pos = 0;
};

// Dot separated path. Array elements are addressed by index: a.b.0.c
static const Value* Resolve(const Value& root, const std::string& path) {
    const Value* current = &root;
    size_t start = 0;
    while (start <= path.size()) {
        size_t dot = path.find('.', start);
        std::string segment = path.substr(
            start, dot == std::string::npos ? std::string::npos : dot - start);

        if (segment.empty()) {
            return nullptr;
        }

        if (current->type == Value::Type::Object && current->object) {
            auto it = current->object->find(segment);
            if (it == current->object->end()) {
                return nullptr;
            }
            current = &it->second;
        } else if (current->type == Value::Type::Array && current->array) {
            char* end = nullptr;
            unsigned long index = strtoul(segment.c_str(), &end, 10);
            if (*end != '\0' || index >= current->array->size()) {
                return nullptr;
            }
            current = &(*current->array)[index];
        } else {
            return nullptr;
        }

        if (dot == std::string::npos) {
            return current;
        }
        start = dot + 1;
    }
    return nullptr;
}

static bool AsDouble(const Value& value, double* out) {
    if (value.type == Value::Type::Number) {
        *out = value.number;
        return true;
    }
    if (value.type == Value::Type::String) {
        const char* start = value.string.c_str();
        char* end = nullptr;
        double parsed = strtod(start, &end);
        if (end == start) {
            return false;
        }
        *out = parsed;
        return true;
    }
    return false;
}

}  // namespace mjson

// =============================================================================
// HTTP
// =============================================================================

struct HInternetDeleter {
    void operator()(void* handle) const {
        if (handle) {
            WinHttpCloseHandle(handle);
        }
    }
};
using UniqueHInternet = std::unique_ptr<void, HInternetDeleter>;

static bool HttpGet(const std::wstring& url,
                    std::string* body,
                    std::wstring* error) {
    URL_COMPONENTS components{};
    components.dwStructSize = sizeof(components);
    components.dwSchemeLength = (DWORD)-1;
    components.dwHostNameLength = (DWORD)-1;
    components.dwUrlPathLength = (DWORD)-1;
    components.dwExtraInfoLength = (DWORD)-1;

    if (!WinHttpCrackUrl(url.c_str(), (DWORD)url.size(), 0, &components)) {
        *error = L"bad URL";
        return false;
    }

    std::wstring host(components.lpszHostName, components.dwHostNameLength);
    std::wstring path(components.lpszUrlPath, components.dwUrlPathLength);
    if (components.dwExtraInfoLength) {
        path.append(components.lpszExtraInfo, components.dwExtraInfoLength);
    }
    if (path.empty()) {
        path = L"/";
    }

    UniqueHInternet session(WinHttpOpen(
        L"WindhawkTaskbarBitcoinPrice/1.0", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
        WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0));
    if (!session) {
        *error = L"no session";
        return false;
    }

    // Kept short so that unloading the mod never waits long on this thread.
    WinHttpSetTimeouts(session.get(), 5000, 5000, 5000, 5000);

    UniqueHInternet connection(
        WinHttpConnect(session.get(), host.c_str(), components.nPort, 0));
    if (!connection) {
        *error = L"no connection";
        return false;
    }

    DWORD requestFlags =
        (components.nScheme == INTERNET_SCHEME_HTTPS) ? WINHTTP_FLAG_SECURE : 0;
    UniqueHInternet request(WinHttpOpenRequest(
        connection.get(), L"GET", path.c_str(), nullptr, WINHTTP_NO_REFERER,
        WINHTTP_DEFAULT_ACCEPT_TYPES, requestFlags));
    if (!request) {
        *error = L"no request";
        return false;
    }

    if (!WinHttpSendRequest(request.get(), L"Accept: application/json\r\n",
                            (DWORD)-1L, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) ||
        !WinHttpReceiveResponse(request.get(), nullptr)) {
        *error = L"offline?";
        return false;
    }

    DWORD statusCode = 0;
    DWORD statusSize = sizeof(statusCode);
    WinHttpQueryHeaders(
        request.get(), WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
        WINHTTP_HEADER_NAME_BY_INDEX, &statusCode, &statusSize, nullptr);
    if (statusCode != 200) {
        wchar_t buffer[32];
        swprintf_s(buffer, L"HTTP %u", statusCode);
        *error = buffer;
        return false;
    }

    body->clear();
    for (;;) {
        DWORD available = 0;
        if (!WinHttpQueryDataAvailable(request.get(), &available)) {
            *error = L"read error";
            return false;
        }
        if (available == 0) {
            break;
        }
        if (body->size() + available > 1024 * 1024) {
            *error = L"response too large";
            return false;
        }
        size_t offset = body->size();
        body->resize(offset + available);
        DWORD read = 0;
        if (!WinHttpReadData(request.get(), body->data() + offset, available,
                             &read)) {
            *error = L"read error";
            return false;
        }
        body->resize(offset + read);
        if (read == 0) {
            break;
        }
    }

    return true;
}

// =============================================================================
// Price source
// =============================================================================

struct SourceRequest {
    std::wstring url;
    std::string pricePath;
    std::string changePath;
    bool changeIsOpenPrice = false;  // change path holds the 24h open price
};

static SourceRequest BuildRequest(const Settings& settings) {
    SourceRequest request;
    std::wstring currency = ToLower(settings.currency);
    if (currency.empty()) {
        currency = L"usd";
    }

    switch (settings.source) {
        case SourceKind::CoinGecko:
            request.url =
                L"https://api.coingecko.com/api/v3/simple/price"
                L"?ids=bitcoin&vs_currencies=" +
                currency + L"&include_24hr_change=true";
            request.pricePath = "bitcoin." + ToUtf8(currency);
            request.changePath = "bitcoin." + ToUtf8(currency) + "_24h_change";
            break;

        case SourceKind::Coinbase:
            request.url = L"https://api.coinbase.com/v2/prices/BTC-" +
                          ToUpper(currency) + L"/spot";
            request.pricePath = "data.amount";
            break;

        case SourceKind::Binance: {
            std::wstring symbol = settings.binanceSymbol.empty()
                                      ? L"BTCUSDT"
                                      : ToUpper(settings.binanceSymbol);
            request.url =
                L"https://api.binance.com/api/v3/ticker/24hr?symbol=" + symbol;
            request.pricePath = "lastPrice";
            request.changePath = "priceChangePercent";
            break;
        }

        case SourceKind::Bitstamp:
            request.url = L"https://www.bitstamp.net/api/v2/ticker/btc" +
                          currency + L"/";
            request.pricePath = "last";
            request.changePath = "open";
            request.changeIsOpenPrice = true;
            break;

        case SourceKind::Custom:
            request.url = settings.customUrl;
            request.pricePath = settings.customPricePath;
            request.changePath = settings.customChangePath;
            break;
    }

    return request;
}

static void FetchOnce() {
    Settings settings;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        settings = g_settings;
    }

    SourceRequest request = BuildRequest(settings);

    PriceData data;
    if (request.url.empty() || request.pricePath.empty()) {
        data.error = L"configure source";
    } else {
        std::string body;
        std::wstring error;
        if (!HttpGet(request.url, &body, &error)) {
            data.error = error;
        } else {
            mjson::Value root;
            mjson::Parser parser(std::move(body));
            if (!parser.Parse(&root)) {
                data.error = L"bad JSON";
            } else {
                const mjson::Value* priceValue =
                    mjson::Resolve(root, request.pricePath);
                double price = 0.0;
                if (!priceValue || !mjson::AsDouble(*priceValue, &price)) {
                    data.error = L"no price at path";
                } else {
                    data.valid = true;
                    data.price = price;

                    if (!request.changePath.empty()) {
                        const mjson::Value* changeValue =
                            mjson::Resolve(root, request.changePath);
                        double change = 0.0;
                        if (changeValue &&
                            mjson::AsDouble(*changeValue, &change)) {
                            if (request.changeIsOpenPrice) {
                                if (change != 0.0) {
                                    data.change =
                                        (price - change) / change * 100.0;
                                    data.hasChange = true;
                                }
                            } else {
                                data.change = change;
                                data.hasChange = true;
                            }
                        }
                    }

                    SYSTEMTIME localTime;
                    GetLocalTime(&localTime);
                    wchar_t buffer[16];
                    swprintf_s(buffer, L"%02u:%02u", localTime.wHour,
                               localTime.wMinute);
                    data.updated = buffer;
                }
            }
        }
    }

    {
        std::lock_guard<std::mutex> lock(g_priceMutex);
        if (!data.valid && g_price.valid) {
            // Keep the last good price on screen, but remember the error.
            g_price.error = data.error;
        } else {
            g_price = data;
        }
    }
}

static std::wstring BuildDisplayText(const Settings& settings,
                                     const PriceData& data) {
    if (!data.valid) {
        return L"BTC " + data.error;
    }

    std::wstring separator = settings.thousandsSeparator;
    if (ToLower(separator) == L"auto") {
        separator = LocaleThousandsSeparator();
    } else if (ToLower(separator) == L"none") {
        separator.clear();
    }

    std::wstring currency = ToLower(settings.currency);
    if (settings.source == SourceKind::Binance) {
        // BTCUSDT -> usdt -> usd, BTCEUR -> eur, and so on.
        std::wstring symbol = ToUpper(settings.binanceSymbol);
        size_t split = symbol.find(L"BTC");
        currency = split == 0 ? ToLower(symbol.substr(3)) : L"usd";
        if (currency == L"usdt" || currency == L"busd" || currency == L"fdusd") {
            currency = L"usd";
        }
        if (currency.empty()) {
            currency = L"usd";
        }
    }

    std::wstring changeAbs =
        data.hasChange
            ? FormatNumber(std::fabs(data.change), settings.changeDecimals, L"")
            : L"";
    std::wstring change =
        data.hasChange
            ? FormatNumber(data.change, settings.changeDecimals, L"")
            : L"";
    std::wstring sign;
    std::wstring arrow;
    if (data.hasChange) {
        if (data.change > 0.0) {
            sign = L"+";
            arrow = L"▲";
        } else if (data.change < 0.0) {
            sign = L"-";
            arrow = L"▼";
        } else {
            arrow = L"–";
        }
    }

    std::wstring sats =
        data.price > 0.0
            ? FormatNumber(100000000.0 / data.price, 0, separator)
            : L"";

    struct Replacement {
        const wchar_t* token;
        std::wstring value;
    };
    const Replacement replacements[] = {
        {L"{price}", FormatNumber(data.price, settings.decimals, separator)},
        {L"{sym}", CurrencySymbol(currency)},
        {L"{cur}", ToUpper(currency)},
        {L"{change}", change},
        {L"{changeAbs}", changeAbs},
        {L"{sign}", sign},
        {L"{arrow}", arrow},
        {L"{sats}", sats},
        {L"{updated}", data.updated},
    };

    std::wstring text = settings.format;
    for (const auto& replacement : replacements) {
        size_t position = 0;
        size_t tokenLength = wcslen(replacement.token);
        while ((position = text.find(replacement.token, position)) !=
               std::wstring::npos) {
            text.replace(position, tokenLength, replacement.value);
            position += replacement.value.size();
        }
    }
    return text;
}

// =============================================================================
// Overlay window
// =============================================================================

static const wchar_t kOverlayClassName[] = L"WindhawkTaskbarBitcoinPrice";

struct Overlay {
    HWND taskbar = nullptr;
    HWND window = nullptr;
    HDC memoryDc = nullptr;
    HBITMAP bitmap = nullptr;
    HBITMAP oldBitmap = nullptr;
    void* bits = nullptr;
    int bitmapWidth = 0;
    int bitmapHeight = 0;

    // Last rendered state, so idle ticks do no work.
    std::wstring lastText;
    Gdiplus::ARGB lastColor = 0;
    int lastX = INT_MIN;
    int lastY = INT_MIN;
    int lastWidth = 0;
    int lastHeight = 0;
};

static std::vector<Overlay> g_overlays;
static ULONG_PTR g_gdiplusToken = 0;

static void ReleaseSurface(Overlay* overlay) {
    if (overlay->memoryDc) {
        if (overlay->oldBitmap) {
            SelectObject(overlay->memoryDc, overlay->oldBitmap);
            overlay->oldBitmap = nullptr;
        }
        DeleteDC(overlay->memoryDc);
        overlay->memoryDc = nullptr;
    }
    if (overlay->bitmap) {
        DeleteObject(overlay->bitmap);
        overlay->bitmap = nullptr;
    }
    overlay->bits = nullptr;
    overlay->bitmapWidth = 0;
    overlay->bitmapHeight = 0;
}

static bool EnsureSurface(Overlay* overlay, int width, int height) {
    if (overlay->bitmap && overlay->bitmapWidth == width &&
        overlay->bitmapHeight == height) {
        return true;
    }
    ReleaseSurface(overlay);

    HDC screenDc = GetDC(nullptr);
    if (!screenDc) {
        return false;
    }
    overlay->memoryDc = CreateCompatibleDC(screenDc);
    ReleaseDC(nullptr, screenDc);
    if (!overlay->memoryDc) {
        return false;
    }

    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;  // top-down
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;

    overlay->bitmap = CreateDIBSection(overlay->memoryDc, &info, DIB_RGB_COLORS,
                                       &overlay->bits, nullptr, 0);
    if (!overlay->bitmap || !overlay->bits) {
        ReleaseSurface(overlay);
        return false;
    }

    overlay->oldBitmap =
        (HBITMAP)SelectObject(overlay->memoryDc, overlay->bitmap);
    overlay->bitmapWidth = width;
    overlay->bitmapHeight = height;
    return true;
}

static UINT GetDpi(HWND window) {
    UINT dpi = GetDpiForWindow(window);
    return dpi ? dpi : 96;
}

static int Scale(int value, UINT dpi) {
    return MulDiv(value, (int)dpi, 96);
}

// Returns the clock rect in taskbar client coordinates, or false if unknown.
static bool TryGetClockRect(HWND taskbar, RECT* out) {
    HWND tray = FindWindowEx(taskbar, nullptr, L"TrayNotifyWnd", nullptr);
    if (!tray) {
        return false;
    }
    HWND clock = FindWindowEx(tray, nullptr, L"TrayClockWClass", nullptr);
    if (!clock || !IsWindowVisible(clock)) {
        return false;
    }
    RECT screenRect;
    if (!GetWindowRect(clock, &screenRect)) {
        return false;
    }
    if (screenRect.right <= screenRect.left) {
        return false;
    }
    POINT topLeft{screenRect.left, screenRect.top};
    POINT bottomRight{screenRect.right, screenRect.bottom};
    if (!ScreenToClient(taskbar, &topLeft) ||
        !ScreenToClient(taskbar, &bottomRight)) {
        return false;
    }
    out->left = topLeft.x;
    out->top = topLeft.y;
    out->right = bottomRight.x;
    out->bottom = bottomRight.y;
    return true;
}

// The ₿ is built rather than typed: a bold B with four stroke ends poking out
// above and below, tilted the way the real mark is. Drawing it means the
// overlay never depends on the chosen font actually carrying U+20BF.
static void DrawCoin(Gdiplus::Graphics& graphics,
                     const Gdiplus::FontFamily* family,
                     Gdiplus::ARGB coinColor,
                     Gdiplus::REAL left,
                     Gdiplus::REAL centreY,
                     Gdiplus::REAL diameter) {
    Gdiplus::SolidBrush coinBrush{Gdiplus::Color(coinColor)};
    graphics.FillEllipse(&coinBrush, left, centreY - diameter / 2.0f, diameter,
                         diameter);

    Gdiplus::SolidBrush white{Gdiplus::Color(255, 255, 255, 255)};
    Gdiplus::Font glyphFont(family, diameter * 0.60f, Gdiplus::FontStyleBold,
                            Gdiplus::UnitPixel);
    if (glyphFont.GetLastStatus() != Gdiplus::Ok) {
        return;
    }

    Gdiplus::StringFormat centred;
    centred.SetAlignment(Gdiplus::StringAlignmentCenter);
    centred.SetLineAlignment(Gdiplus::StringAlignmentCenter);
    centred.SetFormatFlags(Gdiplus::StringFormatFlagsNoClip |
                           Gdiplus::StringFormatFlagsNoWrap);

    Gdiplus::GraphicsState state = graphics.Save();
    graphics.TranslateTransform(left + diameter / 2.0f, centreY);
    graphics.RotateTransform(-13.5f);

    const Gdiplus::REAL barWidth = diameter * 0.075f;
    const Gdiplus::REAL barHeight = diameter * 0.14f;
    const Gdiplus::REAL barLeft = -diameter * 0.13f;
    const Gdiplus::REAL barRight = diameter * 0.045f;
    const Gdiplus::REAL topY = -diameter * 0.42f;
    const Gdiplus::REAL bottomY = diameter * 0.28f;

    graphics.FillRectangle(&white, barLeft, topY, barWidth, barHeight);
    graphics.FillRectangle(&white, barRight, topY, barWidth, barHeight);
    graphics.FillRectangle(&white, barLeft, bottomY, barWidth, barHeight);
    graphics.FillRectangle(&white, barRight, bottomY, barWidth, barHeight);

    graphics.DrawString(L"B", -1, &glyphFont,
                        Gdiplus::RectF(-diameter / 2.0f, -diameter / 2.0f,
                                       diameter, diameter),
                        &centred, &white);

    graphics.Restore(state);
}

// Draws the text and pushes it to the layered window.
static void RedrawOverlay(Overlay* overlay, bool force = false) {
    if (!overlay->window || !IsWindow(overlay->taskbar)) {
        return;
    }

    Settings settings;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        settings = g_settings;
    }
    PriceData data;
    {
        std::lock_guard<std::mutex> lock(g_priceMutex);
        data = g_price;
    }

    std::wstring text = BuildDisplayText(settings, data);
    if (text.empty()) {
        text = L" ";
    }

    RECT taskbarClient;
    if (!GetClientRect(overlay->taskbar, &taskbarClient)) {
        return;
    }
    int taskbarWidth = taskbarClient.right - taskbarClient.left;
    int taskbarHeight = taskbarClient.bottom - taskbarClient.top;
    if (taskbarWidth <= 0 || taskbarHeight <= 0) {
        return;
    }

    UINT dpi = GetDpi(overlay->taskbar);
    Gdiplus::REAL fontSize = (Gdiplus::REAL)Scale(max(6, settings.fontSize), dpi);

    Gdiplus::FontFamily family(settings.fontFamily.c_str());
    Gdiplus::FontFamily fallback(L"Segoe UI");
    const Gdiplus::FontFamily* chosen = &family;
    if (family.GetLastStatus() != Gdiplus::Ok || !family.IsAvailable()) {
        chosen = (fallback.GetLastStatus() == Gdiplus::Ok)
                     ? &fallback
                     : Gdiplus::FontFamily::GenericSansSerif();
    }

    INT style = settings.bold ? Gdiplus::FontStyleBold : Gdiplus::FontStyleRegular;
    Gdiplus::Font font(chosen, fontSize, style, Gdiplus::UnitPixel);
    if (font.GetLastStatus() != Gdiplus::Ok) {
        return;
    }

    Gdiplus::StringFormat format(Gdiplus::StringFormat::GenericTypographic());
    format.SetFormatFlags(format.GetFormatFlags() |
                          Gdiplus::StringFormatFlagsNoClip |
                          Gdiplus::StringFormatFlagsNoWrap);
    format.SetAlignment(Gdiplus::StringAlignmentCenter);
    format.SetLineAlignment(Gdiplus::StringAlignmentCenter);
    format.SetTrimming(Gdiplus::StringTrimmingNone);

    // The wordmark is set in the same family, bold italic, like the logo.
    Gdiplus::Font wordFont(chosen, fontSize * 1.1f,
                           Gdiplus::FontStyleBold | Gdiplus::FontStyleItalic,
                           Gdiplus::UnitPixel);
    const wchar_t kWordmark[] = L"bitcoin";

    // Measure everything on a scratch surface before sizing the window.
    Gdiplus::REAL textWidth = 0.0f;
    Gdiplus::REAL wordWidth = 0.0f;
    {
        Gdiplus::Bitmap scratch(1, 1, PixelFormat32bppPARGB);
        Gdiplus::Graphics graphics(&scratch);
        graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);
        Gdiplus::RectF layoutBox(0, 0, 4096, (Gdiplus::REAL)taskbarHeight);
        Gdiplus::RectF bounds;
        graphics.MeasureString(text.c_str(), -1, &font, layoutBox, &format,
                               &bounds);
        textWidth = bounds.Width;

        if (settings.brandMark == BrandMarkKind::Logo &&
            wordFont.GetLastStatus() == Gdiplus::Ok) {
            graphics.MeasureString(kWordmark, -1, &wordFont, layoutBox, &format,
                                   &bounds);
            wordWidth = bounds.Width;
        }
    }

    int height = taskbarHeight;
    int gap = Scale(6, dpi);

    // Brand block: coin, optionally followed by the wordmark.
    Gdiplus::REAL coinDiameter = 0.0f;
    int brandWidth = 0;
    if (settings.brandMark != BrandMarkKind::None) {
        coinDiameter = fontSize * 1.55f;
        Gdiplus::REAL maxDiameter = (Gdiplus::REAL)max(1, height - Scale(4, dpi));
        coinDiameter = min(coinDiameter, maxDiameter);
        brandWidth = (int)std::ceil(coinDiameter);
        if (wordWidth > 0.0f) {
            brandWidth += (int)std::ceil(wordWidth) + gap / 2;
        }
    }

    int textBlock = (int)std::ceil(textWidth) + 2;
    int contentWidth = textBlock + (brandWidth ? brandWidth + gap : 0);

    int width = settings.width > 0 ? Scale(settings.width, dpi)
                                   : contentWidth + Scale(10, dpi);
    width = max(1, min(width, taskbarWidth));

    if (!EnsureSurface(overlay, width, height)) {
        return;
    }

    // Position.
    int offsetX = Scale(settings.offsetX, dpi);
    int x = 0;
    bool vertical = taskbarHeight > taskbarWidth;

    if (vertical) {
        x = max(0, (taskbarWidth - width) / 2);
    } else {
        switch (settings.anchor) {
            case AnchorKind::Left:
                x = offsetX;
                break;
            case AnchorKind::Center:
                x = (taskbarWidth - width) / 2 + offsetX;
                break;
            case AnchorKind::LeftOfClock: {
                RECT clockRect;
                if (TryGetClockRect(overlay->taskbar, &clockRect)) {
                    x = clockRect.left - width - offsetX;
                } else {
                    x = taskbarWidth - width - offsetX;
                }
                break;
            }
            case AnchorKind::Right:
            default:
                x = taskbarWidth - width - offsetX;
                break;
        }
    }
    x = max(0, min(x, taskbarWidth - width));
    int y = Scale(settings.offsetY, dpi);

    Gdiplus::ARGB colorValue = settings.textColor;
    if (settings.colorByChange && data.valid && data.hasChange) {
        if (data.change > 0.0) {
            colorValue = settings.upColor;
        } else if (data.change < 0.0) {
            colorValue = settings.downColor;
        }
    }

    bool childMode = settings.overlayMode == OverlayMode::Child;

    if (!childMode) {
        // A free-floating topmost window has to track the taskbar's own
        // visibility by hand, and be positioned in screen coordinates.
        if (!IsWindowVisible(overlay->taskbar)) {
            ShowWindow(overlay->window, SW_HIDE);
            return;
        }
        if (!IsWindowVisible(overlay->window)) {
            ShowWindow(overlay->window, SW_SHOWNOACTIVATE);
        }
        POINT origin{x, y};
        ClientToScreen(overlay->taskbar, &origin);
        x = origin.x;
        y = origin.y;
    }

    HWND zOrderAfter = childMode ? HWND_TOP : HWND_TOPMOST;
    bool geometryUnchanged = overlay->lastX == x && overlay->lastY == y &&
                             overlay->lastWidth == width &&
                             overlay->lastHeight == height;

    if (!force && geometryUnchanged && overlay->lastText == text &&
        overlay->lastColor == colorValue) {
        // Nothing to repaint. Just make sure we are still on top of whatever
        // the shell has drawn since the last tick.
        bool alreadyOnTop =
            childMode && GetWindow(overlay->taskbar, GW_CHILD) == overlay->window;
        if (!alreadyOnTop) {
            SetWindowPos(overlay->window, zOrderAfter, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                             SWP_NOOWNERZORDER);
        }
        return;
    }

    // Render.
    {
        Gdiplus::Bitmap surface(width, height, width * 4, PixelFormat32bppPARGB,
                                (BYTE*)overlay->bits);
        if (surface.GetLastStatus() != Gdiplus::Ok) {
            return;
        }
        Gdiplus::Graphics graphics(&surface);
        graphics.SetCompositingMode(Gdiplus::CompositingModeSourceOver);
        graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);

        graphics.Clear(Gdiplus::Color(0, 0, 0, 0));
        Gdiplus::Color background(settings.backgroundColor);
        if (background.GetAlpha() != 0) {
            Gdiplus::SolidBrush backgroundBrush(background);
            graphics.FillRectangle(&backgroundBrush, 0, 0, width, height);
        }

        // Centre the whole block — brand mark plus text — inside the window.
        Gdiplus::REAL contentLeft =
            (Gdiplus::REAL)max(0, (width - contentWidth) / 2);
        Gdiplus::REAL centreY = height / 2.0f;

        if (brandWidth > 0) {
            DrawCoin(graphics, chosen, settings.brandColor, contentLeft, centreY,
                     coinDiameter);

            if (wordWidth > 0.0f) {
                Gdiplus::RectF wordLayout(contentLeft + coinDiameter + gap / 2.0f,
                                          0, wordWidth, (Gdiplus::REAL)height);
                Gdiplus::SolidBrush wordBrush{Gdiplus::Color(colorValue)};
                graphics.DrawString(kWordmark, -1, &wordFont, wordLayout,
                                    &format, &wordBrush);
            }
        }

        Gdiplus::RectF layout(
            contentLeft + (brandWidth ? brandWidth + gap : 0), 0,
            (Gdiplus::REAL)textBlock, (Gdiplus::REAL)height);

        if (settings.shadow) {
            Gdiplus::SolidBrush shadowBrush(Gdiplus::Color(150, 0, 0, 0));
            Gdiplus::RectF shadowLayout = layout;
            shadowLayout.Offset(1.0f, 1.0f);
            graphics.DrawString(text.c_str(), -1, &font, shadowLayout, &format,
                                &shadowBrush);
        }

        // Braces, not parens: SolidBrush x(Color(colorValue)) parses as a
        // function declaration.
        Gdiplus::SolidBrush textBrush{Gdiplus::Color(colorValue)};
        graphics.DrawString(text.c_str(), -1, &font, layout, &format,
                            &textBrush);
        graphics.Flush(Gdiplus::FlushIntentionSync);
    }

    SIZE size{width, height};
    POINT source{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};

    SetWindowPos(overlay->window, zOrderAfter, x, y, width, height,
                 SWP_NOACTIVATE | SWP_NOOWNERZORDER);
    UpdateLayeredWindow(overlay->window, nullptr, nullptr, &size,
                        overlay->memoryDc, &source, 0, &blend, ULW_ALPHA);

    overlay->lastText = text;
    overlay->lastColor = colorValue;
    overlay->lastX = x;
    overlay->lastY = y;
    overlay->lastWidth = width;
    overlay->lastHeight = height;
}

// ShellExecute can block for a while, and this thread's input queue is
// attached to the taskbar's, so it runs on a throwaway thread instead. The
// handle is kept so uninit can wait for it before the mod is unloaded.
static HANDLE g_clickThread = nullptr;

static void OpenUrlAsync(const std::wstring& url) {
    if (g_clickThread) {
        if (WaitForSingleObject(g_clickThread, 0) != WAIT_OBJECT_0) {
            return;  // a launch is already in flight
        }
        CloseHandle(g_clickThread);
        g_clickThread = nullptr;
    }

    auto* target = new std::wstring(url);
    g_clickThread = CreateThread(
        nullptr, 0,
        [](LPVOID parameter) -> DWORD {
            std::unique_ptr<std::wstring> url(
                reinterpret_cast<std::wstring*>(parameter));
            ShellExecute(nullptr, L"open", url->c_str(), nullptr, nullptr,
                         SW_SHOWNORMAL);
            return 0;
        },
        target, 0, nullptr);
    if (!g_clickThread) {
        delete target;
    }
}

static Overlay* FindOverlay(HWND window) {
    for (auto& overlay : g_overlays) {
        if (overlay.window == window) {
            return &overlay;
        }
    }
    return nullptr;
}

static LRESULT CALLBACK OverlayWindowProc(HWND window,
                                          UINT message,
                                          WPARAM wParam,
                                          LPARAM lParam) {
    switch (message) {
        case WM_LBUTTONUP: {
            std::wstring url;
            {
                std::lock_guard<std::mutex> lock(g_settingsMutex);
                url = g_settings.clickUrl;
            }
            if (!url.empty()) {
                OpenUrlAsync(url);
            }
            return 0;
        }

        case WM_RBUTTONUP:
            if (g_refreshEvent) {
                SetEvent(g_refreshEvent);
            }
            return 0;

        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
        case WM_THEMECHANGED:
        case WM_SETTINGCHANGE: {
            Overlay* overlay = FindOverlay(window);
            if (overlay) {
                RedrawOverlay(overlay, /*force=*/true);
            }
            break;
        }

        case WM_NCDESTROY: {
            Overlay* overlay = FindOverlay(window);
            if (overlay) {
                ReleaseSurface(overlay);
                overlay->window = nullptr;
            }
            break;
        }
    }

    return DefWindowProc(window, message, wParam, lParam);
}

static BOOL CALLBACK EnumTaskbarsProc(HWND window, LPARAM lParam) {
    auto* taskbars = reinterpret_cast<std::vector<HWND>*>(lParam);

    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);
    if (processId != GetCurrentProcessId()) {
        return TRUE;
    }

    wchar_t className[64];
    if (!GetClassName(window, className, ARRAYSIZE(className))) {
        return TRUE;
    }

    bool secondary;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        secondary = g_settings.secondaryTaskbars;
    }

    if (wcscmp(className, L"Shell_TrayWnd") == 0 ||
        (secondary && wcscmp(className, L"Shell_SecondaryTrayWnd") == 0)) {
        taskbars->push_back(window);
    }
    return TRUE;
}

static void SyncOverlays() {
    std::vector<HWND> taskbars;
    EnumWindows(EnumTaskbarsProc, reinterpret_cast<LPARAM>(&taskbars));

    // Drop overlays whose taskbar is gone.
    for (size_t i = g_overlays.size(); i-- > 0;) {
        bool stillThere = false;
        for (HWND taskbar : taskbars) {
            if (taskbar == g_overlays[i].taskbar) {
                stillThere = true;
                break;
            }
        }
        if (!stillThere || !IsWindow(g_overlays[i].taskbar)) {
            if (g_overlays[i].window) {
                DestroyWindow(g_overlays[i].window);
            }
            ReleaseSurface(&g_overlays[i]);
            g_overlays.erase(g_overlays.begin() + (ptrdiff_t)i);
        }
    }

    bool clickThrough;
    bool childMode;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        clickThrough = g_settings.clickUrl.empty();
        childMode = g_settings.overlayMode == OverlayMode::Child;
    }

    // Create overlays for new taskbars.
    for (HWND taskbar : taskbars) {
        bool exists = false;
        for (const auto& overlay : g_overlays) {
            if (overlay.taskbar == taskbar) {
                exists = true;
                break;
            }
        }
        if (exists) {
            continue;
        }

        DWORD exStyle = WS_EX_LAYERED | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW;
        if (clickThrough) {
            exStyle |= WS_EX_TRANSPARENT;
        }
        DWORD style = WS_CLIPSIBLINGS;
        HWND parent = nullptr;
        if (childMode) {
            style |= WS_CHILD | WS_VISIBLE;
            parent = taskbar;
        } else {
            style |= WS_POPUP;
            exStyle |= WS_EX_TOPMOST;
        }

        HWND window =
            CreateWindowEx(exStyle, kOverlayClassName, L"", style, 0, 0, 1, 1,
                           parent, nullptr, GetModuleHandle(nullptr), nullptr);
        if (!window) {
            Wh_Log(L"CreateWindowEx failed: %u", GetLastError());
            continue;
        }

        Overlay overlay;
        overlay.taskbar = taskbar;
        overlay.window = window;
        g_overlays.push_back(overlay);
    }
}

static void RedrawAllOverlays(bool force = false) {
    for (auto& overlay : g_overlays) {
        RedrawOverlay(&overlay, force);
    }
}

static void RecreateAllOverlays() {
    for (auto& overlay : g_overlays) {
        if (overlay.window) {
            DestroyWindow(overlay.window);
            overlay.window = nullptr;
        }
        ReleaseSurface(&overlay);
    }
    g_overlays.clear();
    SyncOverlays();
    RedrawAllOverlays();
}

// =============================================================================
// Threads
// =============================================================================

static DWORD WINAPI FetchThreadProc(LPVOID) {
    HANDLE waitHandles[2] = {g_stopEvent, g_refreshEvent};

    for (;;) {
        FetchOnce();

        if (g_uiThreadId) {
            PostThreadMessage(g_uiThreadId, WM_APP_PRICE_UPDATED, 0, 0);
        }

        int seconds;
        {
            std::lock_guard<std::mutex> lock(g_settingsMutex);
            seconds = max(10, g_settings.refreshSeconds);
        }

        DWORD result = WaitForMultipleObjects(2, waitHandles, FALSE,
                                              (DWORD)seconds * 1000);
        if (result == WAIT_OBJECT_0) {
            break;  // stop
        }
    }

    return 0;
}

static DWORD WINAPI UiThreadProc(LPVOID) {
    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    if (Gdiplus::GdiplusStartup(&g_gdiplusToken, &gdiplusStartupInput,
                                nullptr) != Gdiplus::Ok) {
        Wh_Log(L"GdiplusStartup failed");
        return 0;
    }

    WNDCLASSEX windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = OverlayWindowProc;
    windowClass.hInstance = GetModuleHandle(nullptr);
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.lpszClassName = kOverlayClassName;
    RegisterClassEx(&windowClass);

    // Make sure the message queue exists before anything posts to it.
    MSG msg;
    PeekMessage(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);

    // With a NULL window, SetTimer allocates and returns the real timer id.
    g_layoutTimer = SetTimer(nullptr, 0, 1000, nullptr);

    SyncOverlays();
    RedrawAllOverlays();

    while (!g_uninitializing.load()) {
        BOOL result = GetMessage(&msg, nullptr, 0, 0);
        if (result <= 0) {
            break;
        }

        if (msg.hwnd == nullptr) {
            switch (msg.message) {
                case WM_TIMER:
                    if (msg.wParam == g_layoutTimer) {
                        SyncOverlays();
                        RedrawAllOverlays();
                        continue;
                    }
                    break;

                case WM_APP_PRICE_UPDATED:
                    RedrawAllOverlays();
                    continue;

                case WM_APP_SETTINGS_CHANGED:
                    RecreateAllOverlays();
                    continue;
            }
        }

        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    if (g_layoutTimer) {
        KillTimer(nullptr, g_layoutTimer);
        g_layoutTimer = 0;
    }

    for (auto& overlay : g_overlays) {
        if (overlay.window) {
            DestroyWindow(overlay.window);
            overlay.window = nullptr;
        }
        ReleaseSurface(&overlay);
    }
    g_overlays.clear();

    UnregisterClass(kOverlayClassName, GetModuleHandle(nullptr));

    if (g_gdiplusToken) {
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
    }

    return 0;
}

// =============================================================================
// Settings loading
// =============================================================================

static void LoadSettings() {
    Settings settings;

    std::wstring source = GetStringSetting(L"Source");
    if (source == L"coinbase") {
        settings.source = SourceKind::Coinbase;
    } else if (source == L"binance") {
        settings.source = SourceKind::Binance;
    } else if (source == L"bitstamp") {
        settings.source = SourceKind::Bitstamp;
    } else if (source == L"custom") {
        settings.source = SourceKind::Custom;
    } else {
        settings.source = SourceKind::CoinGecko;
    }

    settings.currency = GetStringSetting(L"Currency");
    settings.binanceSymbol = GetStringSetting(L"BinanceSymbol");
    settings.customUrl = GetStringSetting(L"CustomUrl");
    settings.customPricePath = ToUtf8(GetStringSetting(L"CustomPricePath"));
    settings.customChangePath = ToUtf8(GetStringSetting(L"CustomChangePath"));
    settings.refreshSeconds = max(10, Wh_GetIntSetting(L"RefreshSeconds"));

    settings.format = GetStringSetting(L"Format");
    settings.decimals = Wh_GetIntSetting(L"Decimals");
    settings.changeDecimals = Wh_GetIntSetting(L"ChangeDecimals");
    settings.thousandsSeparator = GetStringSetting(L"ThousandsSeparator");

    settings.overlayMode = GetStringSetting(L"OverlayMode") == L"topmost"
                               ? OverlayMode::Topmost
                               : OverlayMode::Child;

    std::wstring anchor = GetStringSetting(L"Anchor");
    if (anchor == L"left") {
        settings.anchor = AnchorKind::Left;
    } else if (anchor == L"center") {
        settings.anchor = AnchorKind::Center;
    } else if (anchor == L"leftOfClock") {
        settings.anchor = AnchorKind::LeftOfClock;
    } else {
        settings.anchor = AnchorKind::Right;
    }

    settings.offsetX = Wh_GetIntSetting(L"OffsetX");
    settings.offsetY = Wh_GetIntSetting(L"OffsetY");
    settings.width = Wh_GetIntSetting(L"Width");

    std::wstring brandMark = GetStringSetting(L"BrandMark");
    if (brandMark == L"mark") {
        settings.brandMark = BrandMarkKind::Mark;
    } else if (brandMark == L"logo") {
        settings.brandMark = BrandMarkKind::Logo;
    } else {
        settings.brandMark = BrandMarkKind::None;
    }
    settings.brandColor = ParseColor(GetStringSetting(L"BrandColor"), 0xFFF7931A);

    // Resolve "auto" / 0 against what Windows is actually using, once here,
    // so the render path never has to care.
    std::wstring systemFace = L"Segoe UI";
    int systemSizePx = 12;
    ResolveSystemFont(&systemFace, &systemSizePx);

    settings.fontFamily = GetStringSetting(L"FontFamily");
    if (settings.fontFamily.empty() || ToLower(settings.fontFamily) == L"auto") {
        settings.fontFamily = systemFace;
    }
    settings.fontSize = Wh_GetIntSetting(L"FontSize");
    if (settings.fontSize <= 0) {
        settings.fontSize = systemSizePx;
    }
    settings.bold = Wh_GetIntSetting(L"Bold") != 0;

    settings.textColor = ParseColor(GetStringSetting(L"TextColor"), 0xFFFFFFFF);
    settings.colorByChange = Wh_GetIntSetting(L"ColorByChange") != 0;
    settings.upColor = ParseColor(GetStringSetting(L"UpColor"), 0xFF4ADE80);
    settings.downColor = ParseColor(GetStringSetting(L"DownColor"), 0xFFF87171);
    settings.backgroundColor =
        ParseColor(GetStringSetting(L"BackgroundColor"), 0x00000000);
    settings.shadow = Wh_GetIntSetting(L"Shadow") != 0;

    settings.clickUrl = GetStringSetting(L"ClickUrl");
    settings.secondaryTaskbars = Wh_GetIntSetting(L"SecondaryTaskbars") != 0;

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = settings;
}

// =============================================================================
// Mod entry points
// =============================================================================

// Threads must be fully joined before the mod's DLL can be unloaded, so this
// is shared between the failure path in init and the normal uninit path.
static void StopThreads() {
    g_uninitializing.store(true);

    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    if (g_uiThreadId) {
        PostThreadMessage(g_uiThreadId, WM_QUIT, 0, 0);
    }

    if (g_fetchThread) {
        WaitForSingleObject(g_fetchThread, INFINITE);
        CloseHandle(g_fetchThread);
        g_fetchThread = nullptr;
    }
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, INFINITE);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }
    if (g_clickThread) {
        WaitForSingleObject(g_clickThread, INFINITE);
        CloseHandle(g_clickThread);
        g_clickThread = nullptr;
    }

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
    if (g_refreshEvent) {
        CloseHandle(g_refreshEvent);
        g_refreshEvent = nullptr;
    }
    g_uiThreadId = 0;
}

BOOL Wh_ModInit() {
    Wh_Log(L"Init");

    LoadSettings();

    g_stopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    g_refreshEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_refreshEvent) {
        return FALSE;
    }

    g_uiThread = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0,
                              &g_uiThreadId);
    if (!g_uiThread) {
        StopThreads();
        return FALSE;
    }

    g_fetchThread =
        CreateThread(nullptr, 0, FetchThreadProc, nullptr, 0, nullptr);
    if (!g_fetchThread) {
        StopThreads();
        return FALSE;
    }

    return TRUE;
}

void Wh_ModSettingsChanged() {
    Wh_Log(L"Settings changed");

    LoadSettings();

    if (g_refreshEvent) {
        SetEvent(g_refreshEvent);
    }
    if (g_uiThreadId) {
        PostThreadMessage(g_uiThreadId, WM_APP_SETTINGS_CHANGED, 0, 0);
    }
}

void Wh_ModUninit() {
    Wh_Log(L"Uninit");
    StopThreads();
}
