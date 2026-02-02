import os
import json
import datetime
import argparse

DASHBOARD_TEMPLATE = """
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Lemon Logger Dashboard</title>
    <style>
        :root {{ --bg: #0f172a; --card: #1e293b; --text: #e2e8f0; --accent: #facc15; --danger: #ef4444; --success: #22c55e; --info: #3b82f6; }}
        body {{ font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif; background: var(--bg); color: var(--text); margin: 0; padding: 2rem; }}
        .container {{ max-width: 1200px; margin: 0 auto; }}
        h1 {{ border-bottom: 2px solid var(--accent); padding-bottom: 1rem; color: var(--accent); }}
        .grid {{ display: grid; grid-template-columns: repeat(auto-fill, minmax(300px, 1fr)); gap: 1.5rem; margin-top: 2rem; }}
        .card {{ background: var(--card); border-radius: 12px; padding: 1.5rem; transition: transform 0.2s; box-shadow: 0 4px 6px rgba(0,0,0,0.2); }}
        .card:hover {{ transform: translateY(-5px); border: 1px solid var(--accent); }}
        .status-dot {{ height: 10px; width: 10px; background-color: #bbb; border-radius: 50%; display: inline-block; margin-right: 5px; }}
        .status-analyzed {{ background-color: var(--success); }}
        .status-new {{ background-color: var(--danger); }}
        .meta {{ font-size: 0.85rem; color: #94a3b8; margin-top: 0.5rem; }}
        .reason {{ font-weight: bold; margin: 1rem 0; font-size: 1.1rem; color: #fff; }}
        a {{ text-decoration: none; color: inherit; display: block; height: 100%; }}
        .empty {{ text-align: center; color: #64748b; margin-top: 4rem; }}
        .stats {{ display: flex; gap: 2rem; margin-bottom: 2rem; background: rgba(255,255,255,0.05); padding: 1rem; border-radius: 8px; }}
        .stat-box {{ text-align: center; }}
        .stat-val {{ font-size: 2rem; font-weight: bold; color: var(--accent); }}
        .stat-lbl {{ font-size: 0.8rem; text-transform: uppercase; }}
    </style>
</head>
<body>
    <div class="container">
        <h1>🍋 Lemon Logger Dashboard</h1>
        
        <div class="stats">
            <div class="stat-box">
                <div class="stat-val">{total_incidents}</div>
                <div class="stat-lbl">Total Incidents</div>
            </div>
            <div class="stat-box">
                <div class="stat-val">{analyzed_incidents}</div>
                <div class="stat-lbl">Analyzed</div>
            </div>
            <div class="stat-box">
                <div class="stat-val">{new_incidents}</div>
                <div class="stat-lbl">Pending Analysis</div>
            </div>
        </div>

        <div class="grid">
            {cards_html}
        </div>
    </div>
</body>
</html>
"""

def get_dashboard_html(bundles_dir):
    if not os.path.exists(bundles_dir):
        return f"<h1>Error: Directory not found: {bundles_dir}</h1>"

    incidents = []
    
    # 1. Scan for incidents
    for entry in os.scandir(bundles_dir):
        if entry.is_dir():
            incident_data = {}
            incident_path = entry.path
            
            # Look for incident.json
            try:
                with open(os.path.join(incident_path, "incident.json"), 'r') as f:
                    incident_data = json.load(f)
            except:
                continue # not a valid bundle
            
            # Check if analyzed
            report_path = os.path.join(incident_path, "report.html")
            is_analyzed = os.path.exists(report_path)
            
            # Get timestamp
            ts_str = incident_data.get('timestamp_utc', '0')
            try:
                ts = datetime.datetime.fromtimestamp(int(ts_str))
                date_str = ts.strftime("%Y-%m-%d %H:%M:%S")
            except:
                date_str = "Unknown Date"
            
            incidents.append({
                'path': incident_path,
                'rel_path': entry.name,
                'id': incident_data.get('incident_id', entry.name),
                'reason': incident_data.get('reason', 'Unknown Reason'),
                'date': date_str,
                'timestamp': int(ts_str) if ts_str.isdigit() else 0,
                'analyzed': is_analyzed
            })
    
    # Sort by new
    incidents.sort(key=lambda x: x['timestamp'], reverse=True)
    
    # 2. Generate Cards
    cards_html = ""
    analyzed_count = 0
    
    for inc in incidents:
        status_class = "status-analyzed" if inc['analyzed'] else "status-new"
        status_text = "Analyzed" if inc['analyzed'] else "Pending (Click to Analyze)"
        if inc['analyzed']: analyzed_count += 1
        
        # Link logic
        if inc['analyzed']:
            # static link for now, server will handle serving this file
            link = f"{inc['rel_path']}/report.html"
            click_attr = ""
            card_action = ""
        else:
            link = "#"
            # Call analyze endpoint
            click_attr = f"onclick=\"analyzeBundle('{inc['rel_path']}'); return false;\""
            card_action = "cursor: pointer;"
        
        cards_html += f"""
        <a href="{link}" {click_attr} style="text-decoration: none; color: inherit; display: block;">
            <div class="card" style="{card_action}">
                <div><span class="status-dot {status_class}"></span> {status_text}</div>
                <div class="reason">{inc['reason']}</div>
                <div class="meta">ID: {inc['id']}</div>
                <div class="meta">📅 {inc['date']}</div>
            </div>
        </a>
        """
        
    if not incidents:
        cards_html = "<div class='empty'>No incidents found. Go crash something! 🍋</div>"

    # Add Script for Analysis
    script = """
    <script>
    async function analyzeBundle(bundleName) {
        const btn = event.currentTarget.querySelector('.card');
        const originalText = btn.innerHTML;
        btn.innerHTML = '<div style="text-align:center; color: var(--accent);">🍋 Analyzing... Please wait...</div>';
        
        try {
            const response = await fetch('/analyze', {
                method: 'POST',
                headers: {'Content-Type': 'application/json'},
                body: JSON.stringify({bundle: bundleName})
            });
            
            if (response.ok) {
                window.location.reload();
            } else {
                alert("Analysis failed: " + await response.text());
                btn.innerHTML = originalText;
            }
        } catch (e) {
            alert("Error: " + e);
            btn.innerHTML = originalText;
        }
    }
    </script>
    """

    # 3. Write HTML
    html = DASHBOARD_TEMPLATE.format(
        total_incidents=len(incidents),
        analyzed_incidents=analyzed_count,
        new_incidents=len(incidents) - analyzed_count,
        cards_html=cards_html
    ) + script
    
    return html

def generate_dashboard(bundles_dir):
    html = get_dashboard_html(bundles_dir)
    out_path = os.path.join(bundles_dir, "index.html")
    with open(out_path, 'w') as f:
        f.write(html)
    print(f"✅ Dashboard generated at: {out_path}")

if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--dir", default="./llf_bundles", help="Path to bundles directory")
    args = parser.parse_args()
    
    generate_dashboard(args.dir)
