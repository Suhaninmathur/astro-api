# AstroVision API 🔮

C++ REST API using Crow framework for astrology predictions.

## Endpoints

| Method | Route | Description |
|--------|-------|-------------|
| GET  | `/`            | Health check |
| POST | `/api/predict` | Get astro prediction |
| GET  | `/api/tip`     | Random astro tip |

## POST /api/predict

**Request:**
```json
{
  "name":  "Suhani",
  "dob":   "15-08-2000",
  "place": "Delhi"
}
```

**Response:**
```json
{
  "name":         "Suhani",
  "dob":          "15-08-2000",
  "place":        "Delhi",
  "zodiac":       "Leo",
  "luckyNumber":  6,
  "luckyColor":   "Gold",
  "element":      "Fire",
  "rulingPlanet": "Sun",
  "trait":        "Confident and generous, you shine wherever you go.",
  "tip":          "Follow your intuition and stay positive."
}
```

## Deploy on Render
1. Push to GitHub
2. Render → New Web Service → Docker → Port 8080 → Deploy
