# Git & GitHub Upload Guide

## Quick Basic Workflow (Simple Method)

If you just want the straightforward sequence of commands, here it is:

```bash
cd IoT-Air-Quality-Pollution-Monitoring-Dashboard

git init
git add .
git branch -M main
git commit -m "Initial commit: IoT Air Quality Monitoring project"

git remote add origin https://github.com/<username>/IoT-Air-Quality-Pollution-Monitoring-Dashboard.git
git push -u origin main
```

That's it — this is the simple/old method. The rest of this guide below is an
optional, more detailed version with safety checks and incremental commits if
you want to be extra careful (e.g., about accidentally pushing API keys).

---


## 1. Repository Details
- **Name:** `IoT-Air-Quality-Pollution-Monitoring-Dashboard`
- **Description:** ESP32-based air quality & pollution monitoring system with real hardware + Python virtual simulation, cloud dashboard, and alerting.
- **Tags/Topics:** `iot`, `esp32`, `air-quality`, `environmental-monitoring`, `python`, `arduino`, `thingspeak`, `embedded-systems`, `dashboard`
- **Visibility:** Public (so it's visible as proof-of-work)
- **License:** MIT (optional, add via GitHub UI when creating repo)

## 2. Check Git is Installed

```bash
git --version
```
If this fails, install Git first:
- Windows: https://git-scm.com/downloads
- Linux: `sudo apt install git`
- Mac: `brew install git`

## 3. One-Time Setup

```bash
# Configure identity (if not already done)
git config --global user.name "Your Name"
git config --global user.email "you@example.com"

# Verify config
git config --global --list

# Navigate into the project folder
cd IoT-Air-Quality-Pollution-Monitoring-Dashboard

# Initialize git
git init
git branch -M main

# Confirm repo initialized and check current status
git status
```

## 4. Create the Remote Repository
1. Go to https://github.com/new
2. Repo name: `IoT-Air-Quality-Pollution-Monitoring-Dashboard`
3. Add the description and topics above.
4. **Do NOT** initialize with a README (you already have one) — leave it empty.
5. Copy the remote URL, e.g. `https://github.com/<username>/IoT-Air-Quality-Pollution-Monitoring-Dashboard.git`

```bash
git remote add origin https://github.com/<username>/IoT-Air-Quality-Pollution-Monitoring-Dashboard.git

# Verify remote was added correctly
git remote -v
```

## 5. Before Your First Commit — Safety Check
- Confirm `.gitignore` excludes `.env`, `secrets.h`, `venv/`, `__pycache__/`.
- Open `arduino_code/air_quality_monitor.ino` and make sure WiFi/ThingSpeak
  credentials are placeholders (`YOUR_WIFI_SSID`, `YOUR_WRITE_API_KEY`), **not**
  your real ones.
- If you used real keys while testing, replace them with placeholders again
  before committing.

```bash
# See exactly what files git is tracking/about to add
git status

# Double-check .gitignore is working (these should NOT be listed)
git status --ignored
```

## 6. Recommended Commit Plan (incremental, shows progression)

```bash
# Commit 1 - project skeleton
git add README.md .gitignore requirements.txt
git status              # confirm only intended files are staged
git commit -m "Initial commit: project structure, README, requirements"

# Commit 2 - hardware code + circuit
git add arduino_code/ circuit_diagram/
git status
git commit -m "Add ESP32 firmware and circuit/wiring guide"

# Commit 3 - virtual simulation
git add python_simulation/ main.py
git status
git commit -m "Add Python virtual simulation, classification and alert logic"

# Commit 4 - dashboard docs
git add dashboard/
git status
git commit -m "Add ThingSpeak/Blynk dashboard setup guide"

# Commit 5 - generated outputs/sample data (after running main.py)
git add data/ outputs/ reports/
git status
git commit -m "Add sample sensor logs, charts, and generated report"

# Commit 6 - screenshots
git add images/
git status
git commit -m "Add proof-of-work screenshots (simulation, dashboard, GitHub)"

# Commit 7 - docs (interview prep, screenshots checklist, git guide)
git add docs/
git status
git commit -m "Add interview preparation notes and screenshots checklist"

# Review full commit history
git log --oneline
```

## 7. Push to GitHub

```bash
# First push - sets upstream tracking branch
git push -u origin main
```

If GitHub asks for authentication and rejects your password, you need a
**Personal Access Token (PAT)** instead of your account password:
1. GitHub → Settings → Developer settings → Personal access tokens → Generate new token (classic)
2. Scope: `repo`
3. Use the token in place of your password when prompted.

If the push is rejected because the remote has commits you don't have locally:
```bash
git pull origin main --allow-unrelated-histories
git push -u origin main
```

## 8. Verify on GitHub
- Refresh the repo page in your browser — confirm all folders/files appear.
- Click into `README.md` and confirm it renders correctly with images.
- Check `git log --oneline` matches the commit history shown on GitHub's "Commits" page.

## 9. After Pushing — Polish the Repo Page
- Add a short "About" description and topics on the repo's main page.
- Add a screenshot (e.g., dashboard chart or Wokwi simulation) near the top of the README using:
  ```markdown
  ![Dashboard Chart](images/07_dashboard_charts.png)
  ```
- Pin this repo on your GitHub profile if it's a strong proof-of-work piece.
- Enable "Issues" if you plan to track future improvements as tasks.

## 10. Updating Later (typical workflow)

```bash
# Always check status before adding
git status

# See exactly what changed (before staging)
git diff

git add <changed files>
git commit -m "Describe what changed"

# Pull latest changes first if working across multiple machines
git pull origin main

git push
```

## 11. Useful Inspection Commands
```bash
git log --oneline --graph --all   # visual commit history
git show --stat HEAD              # files changed in last commit
git diff --staged                 # review staged changes before committing
git remote -v                     # confirm remote URL
git branch -a                     # list all branches
```

## 12. Common Mistakes to Avoid
- Committing real WiFi passwords or ThingSpeak/Blynk API keys.
- Forgetting `.gitignore` before the first commit (hard to fully remove secrets later — requires history rewrite).
- Committing huge binary files (large images/videos) — keep screenshots reasonably sized (<1MB each).
- Empty or generic commit messages like "update" — use descriptive messages as shown above.
- Not testing `python main.py` after cloning fresh (to confirm the repo is actually runnable end-to-end).
- Forgetting `git status` before `git add .` — easy way to accidentally commit secrets or junk files.

## 13. Accidentally Committed a Secret? (Emergency Fix)
If you committed a real API key/password **before pushing**:
```bash
git reset --soft HEAD~1   # undo last commit, keep changes staged
# fix the file to remove the secret, then re-commit
```
If you already **pushed** a secret:
1. Immediately revoke/regenerate that key on ThingSpeak/Blynk/GitHub.
2. Remove it from the file and commit/push the fix.
3. For full history removal, use `git filter-repo` or BFG Repo-Cleaner (advanced — search "BFG Repo-Cleaner remove secret from git history").
