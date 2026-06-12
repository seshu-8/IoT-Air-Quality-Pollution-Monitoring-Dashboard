# Git & GitHub Upload Guide

## 1. Repository Details
- **Name:** `IoT-Air-Quality-Pollution-Monitoring-Dashboard`
- **Description:** ESP32-based air quality & pollution monitoring system with real hardware + Python virtual simulation, cloud dashboard, and alerting.
- **Tags/Topics:** `iot`, `esp32`, `air-quality`, `environmental-monitoring`, `python`, `arduino`, `thingspeak`, `embedded-systems`, `dashboard`
- **Visibility:** Public (so it's visible as proof-of-work)
- **License:** MIT (optional, add via GitHub UI when creating repo)

## 2. One-Time Setup

```bash
# Configure identity (if not already done)
git config --global user.name "Your Name"
git config --global user.email "you@example.com"

# Navigate into the project folder
cd IoT-Air-Quality-Pollution-Monitoring-Dashboard

# Initialize git
git init
git branch -M main
```

## 3. Create the Remote Repository
1. Go to https://github.com/new
2. Repo name: `IoT-Air-Quality-Pollution-Monitoring-Dashboard`
3. Add the description and topics above.
4. **Do NOT** initialize with a README (you already have one) — leave it empty.
5. Copy the remote URL, e.g. `https://github.com/<username>/IoT-Air-Quality-Pollution-Monitoring-Dashboard.git`

```bash
git remote add origin https://github.com/<username>/IoT-Air-Quality-Pollution-Monitoring-Dashboard.git
```

## 4. Before Your First Commit — Safety Check
- Confirm `.gitignore` excludes `.env`, `secrets.h`, `venv/`, `__pycache__/`.
- Open `arduino_code/air_quality_monitor.ino` and make sure WiFi/ThingSpeak
  credentials are placeholders (`YOUR_WIFI_SSID`, `YOUR_WRITE_API_KEY`), **not**
  your real ones.
- If you used real keys while testing, replace them with placeholders again
  before committing.

## 5. Recommended Commit Plan (incremental, shows progression)

```bash
# Commit 1 - project skeleton
git add README.md .gitignore requirements.txt
git commit -m "Initial commit: project structure, README, requirements"

# Commit 2 - hardware code + circuit
git add arduino_code/ circuit_diagram/
git commit -m "Add ESP32 firmware and circuit/wiring guide"

# Commit 3 - virtual simulation
git add python_simulation/ main.py
git commit -m "Add Python virtual simulation, classification and alert logic"

# Commit 4 - dashboard docs
git add dashboard/
git commit -m "Add ThingSpeak/Blynk dashboard setup guide"

# Commit 5 - generated outputs/sample data (after running main.py)
git add data/ outputs/ reports/
git commit -m "Add sample sensor logs, charts, and generated report"

# Commit 6 - screenshots
git add images/
git commit -m "Add proof-of-work screenshots (simulation, dashboard, GitHub)"

# Commit 7 - docs (interview prep, screenshots checklist)
git add docs/
git commit -m "Add interview preparation notes and screenshots checklist"
```

## 6. Push to GitHub

```bash
git push -u origin main
```

## 7. After Pushing — Polish the Repo Page
- Add a short "About" description and topics on the repo's main page.
- Add a screenshot (e.g., dashboard chart or Wokwi simulation) near the top of the README using:
  ```markdown
  ![Dashboard Chart](images/07_dashboard_charts.png)
  ```
- Pin this repo on your GitHub profile if it's a strong proof-of-work piece.
- Enable "Issues" if you plan to track future improvements as tasks.

## 8. Updating Later (typical workflow)

```bash
git add <changed files>
git commit -m "Describe what changed"
git push
```

## 9. Common Mistakes to Avoid
- Committing real WiFi passwords or ThingSpeak/Blynk API keys.
- Forgetting `.gitignore` before the first commit (hard to fully remove secrets later — requires history rewrite).
- Committing huge binary files (large images/videos) — keep screenshots reasonably sized (<1MB each).
- Empty or generic commit messages like "update" — use descriptive messages as shown above.
- Not testing `python main.py` after cloning fresh (to confirm the repo is actually runnable end-to-end).
