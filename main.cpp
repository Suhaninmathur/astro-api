#define CROW_USE_BOOST 0
#define ASIO_STANDALONE
#include "crow_all.h"
#include <string>
#include <vector>
#include <sstream>
#include <cstdlib>
#include <ctime>
using namespace std;

// ══════════════════════════════════════════
//   ASTROVISION — Crow REST API
//   POST /api/predict  { name, dob, place }
//   GET  /api/tip
//   GET  /
// ══════════════════════════════════════════

// ─── Astro Logic ──────────────────────────

struct AstroResult {
    string zodiac;
    int    luckyNumber;
    string luckyColor;
    string element;
    string planet;
    string trait;
};

void extractDate(const string& dob, int& day, int& month, int& year) {
    char dash;
    stringstream ss(dob);
    ss >> day >> dash >> month >> dash >> year;
}

string getZodiac(int day, int month) {
    if ((month==3  && day>=21) || (month==4  && day<=19)) return "Aries";
    if ((month==4  && day>=20) || (month==5  && day<=20)) return "Taurus";
    if ((month==5  && day>=21) || (month==6  && day<=20)) return "Gemini";
    if ((month==6  && day>=21) || (month==7  && day<=22)) return "Cancer";
    if ((month==7  && day>=23) || (month==8  && day<=22)) return "Leo";
    if ((month==8  && day>=23) || (month==9  && day<=22)) return "Virgo";
    if ((month==9  && day>=23) || (month==10 && day<=22)) return "Libra";
    if ((month==10 && day>=23) || (month==11 && day<=21)) return "Scorpio";
    if ((month==11 && day>=22) || (month==12 && day<=21)) return "Sagittarius";
    if ((month==12 && day>=22) || (month==1  && day<=19)) return "Capricorn";
    if ((month==1  && day>=20) || (month==2  && day<=18)) return "Aquarius";
    return "Pisces";
}

int getLuckyNumber(int day, int month, int year) {
    int sum = 0;
    string numbers = to_string(day) + to_string(month) + to_string(year);
    for (char c : numbers) sum += c - '0';
    while (sum > 9) {
        int temp = 0;
        while (sum > 0) { temp += sum % 10; sum /= 10; }
        sum = temp;
    }
    return sum;
}

string getLuckyColor(const string& z) {
    if (z=="Aries")       return "Red";
    if (z=="Taurus")      return "Green";
    if (z=="Gemini")      return "Yellow";
    if (z=="Cancer")      return "White";
    if (z=="Leo")         return "Gold";
    if (z=="Virgo")       return "Blue";
    if (z=="Libra")       return "Pink";
    if (z=="Scorpio")     return "Maroon";
    if (z=="Sagittarius") return "Purple";
    if (z=="Capricorn")   return "Brown";
    if (z=="Aquarius")    return "Sky Blue";
    return "Sea Green";
}

string getElement(const string& z) {
    if (z=="Aries"  || z=="Leo"         || z=="Sagittarius") return "Fire";
    if (z=="Taurus" || z=="Virgo"       || z=="Capricorn")   return "Earth";
    if (z=="Gemini" || z=="Libra"       || z=="Aquarius")    return "Air";
    return "Water";
}

string getPlanet(const string& z) {
    if (z=="Aries")       return "Mars";
    if (z=="Taurus")      return "Venus";
    if (z=="Gemini")      return "Mercury";
    if (z=="Cancer")      return "Moon";
    if (z=="Leo")         return "Sun";
    if (z=="Virgo")       return "Mercury";
    if (z=="Libra")       return "Venus";
    if (z=="Scorpio")     return "Mars";
    if (z=="Sagittarius") return "Jupiter";
    if (z=="Capricorn")   return "Saturn";
    if (z=="Aquarius")    return "Saturn";
    return "Jupiter";
}

string getTrait(const string& z) {
    if (z=="Aries")       return "Bold and ambitious, you lead with passion.";
    if (z=="Taurus")      return "Grounded and reliable, you value stability.";
    if (z=="Gemini")      return "Curious and adaptable, you thrive on variety.";
    if (z=="Cancer")      return "Intuitive and caring, you protect your loved ones.";
    if (z=="Leo")         return "Confident and generous, you shine wherever you go.";
    if (z=="Virgo")       return "Analytical and diligent, you seek perfection.";
    if (z=="Libra")       return "Balanced and charming, you seek harmony always.";
    if (z=="Scorpio")     return "Intense and determined, you never give up.";
    if (z=="Sagittarius") return "Free-spirited and optimistic, you love adventure.";
    if (z=="Capricorn")   return "Disciplined and patient, you achieve your goals.";
    if (z=="Aquarius")    return "Original and independent, you think ahead of time.";
    return "Empathetic and artistic, you feel deeply.";
}

const vector<string> TIPS = {
    "Follow your intuition — it knows the path your mind hasn't found yet.",
    "The stars align for those who take action today.",
    "Wear your lucky color this week to attract positive energy.",
    "Meditate in the morning to connect with your ruling planet's energy.",
    "A new opportunity is approaching — keep your mind open.",
    "Trust the timing of your life. Your chart says patience pays off.",
    "Write down 3 goals today — the universe rewards clarity.",
    "Avoid major decisions on a new moon — wait for the full moon.",
};

// ─── CORS helper ──────────────────────────
void addCORS(crow::response& res) {
    res.add_header("Access-Control-Allow-Origin",  "*");
    res.add_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
    res.add_header("Access-Control-Allow-Headers", "Content-Type");
}

// ─── Main ─────────────────────────────────
int main() {
    srand((unsigned)time(nullptr));
    crow::SimpleApp app;

    // GET / — health check
    CROW_ROUTE(app, "/")([](){
        crow::json::wvalue r;
        r["status"]  = "ok";
        r["service"] = "AstroVision API";
        return r;
    });

    // POST /api/predict
    // Body: { "name":"Suhani", "dob":"15-08-2000", "place":"Delhi" }
    CROW_ROUTE(app, "/api/predict").methods("POST"_method)
    ([](const crow::request& req, crow::response& res){
        addCORS(res);

        auto body = crow::json::load(req.body);
        if (!body) {
            res.code = 400;
            res.write("{\"error\":\"Invalid JSON\"}");
            res.end(); return;
        }

        for (auto f : {"name","dob","place"}) {
            if (!body.has(f)) {
                res.code = 400;
                res.write("{\"error\":\"Missing field: " + string(f) + "\"}");
                res.end(); return;
            }
        }

        string name  = body["name"].s();
        string dob   = body["dob"].s();
        string place = body["place"].s();

        int day=0, month=0, year=0;
        extractDate(dob, day, month, year);

        if (day==0 || month==0 || year==0) {
            res.code = 400;
            res.write("{\"error\":\"Invalid DOB format. Use DD-MM-YYYY\"}");
            res.end(); return;
        }

        string zodiac  = getZodiac(day, month);
        int    lucky   = getLuckyNumber(day, month, year);
        string color   = getLuckyColor(zodiac);
        string element = getElement(zodiac);
        string planet  = getPlanet(zodiac);
        string trait   = getTrait(zodiac);

        crow::json::wvalue r;
        r["name"]        = name;
        r["dob"]         = dob;
        r["place"]       = place;
        r["zodiac"]      = zodiac;
        r["luckyNumber"] = lucky;
        r["luckyColor"]  = color;
        r["element"]     = element;
        r["rulingPlanet"]= planet;
        r["trait"]       = trait;
        r["tip"]         = "Follow your intuition and stay positive.";

        res.write(r.dump());
        res.end();
    });

    // GET /api/tip
    CROW_ROUTE(app, "/api/tip")([](){
        crow::json::wvalue r;
        r["tip"] = TIPS[rand() % TIPS.size()];
        return r;
    });

    uint16_t port = 8080;
    if (const char* p = getenv("PORT")) port = (uint16_t)atoi(p);
    app.port(port).multithreaded().run();
    return 0;
}
