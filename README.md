# Campus Transport Planner

A responsive browser-based app for planning campus bus routes.

## Run locally
1. Extract this ZIP file.
2. Open `index.html` in Chrome, Edge, or another modern browser.
3. Edit the sample stops and fleet/cost settings, or add your own stops.

## Publish using GitHub Pages
1. Sign in to GitHub and create a new **Public** repository (for example, `campus-transport-planner`).
2. Upload all files from this folder. Keep `index.html` in the repository's root.
3. Open **Settings → Pages**.
4. Under **Build and deployment**, choose **Deploy from a branch**.
5. Select branch **main** and folder **/(root)**, then click **Save**.
6. Wait for the deployment to finish. GitHub will show the website URL in the Pages section.

## Data storage
The web app saves stops and settings in the browser's `localStorage`. This means changes stay in the same browser/device and are not automatically shared with other users. Use **Export data (JSON)** to download a backup. The original C program is also included as `campus_transport.c`.

## Sample data warning
The included route names, distances, student counts, and cost settings are demonstration values. Replace them with actual survey data before using the results for real transport decisions.

## Project contents
- `index.html` — complete web application.
- `campus_transport.c` — C language console version.
- `README.md` — setup and GitHub Pages deployment guide.
- `Project_Report.pdf` — project report.
