import sys
import os
import json
import urllib.request
import urllib.error
import argparse
from datetime import datetime

# --- Configuration ---
CONFIG_FILE = os.path.expanduser("~/.llf_config.json")

def load_config():
    if os.path.exists(CONFIG_FILE):
        try:
            with open(CONFIG_FILE, 'r') as f:
                return json.load(f)
        except:
            return {}
    return {}

# --- HTML Template with Chart.js ---
HTML_TEMPLATE = """
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Lemon Analysis: {incident_id}</title>
    <script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
    <style>
        :root {{ --bg: #0f172a; --card: #1e293b; --text: #e2e8f0; --accent: #facc15; --danger: #ef4444; --success: #22c55e; --info: #3b82f6; }}
        body {{ font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif; background: var(--bg); color: var(--text); margin: 0; padding: 2rem; line-height: 1.6; }}
        .container {{ max-width: 1100px; margin: 0 auto; }}
        h1, h2, h3 {{ color: var(--accent); }}
        .header {{ display: flex; justify-content: space-between; align-items: center; border-bottom: 2px solid var(--accent); padding-bottom: 1rem; margin-bottom: 2rem; }}
        .card {{ background: var(--card); border-radius: 12px; padding: 1.5rem; margin-bottom: 1.5rem; box-shadow: 0 4px 6px rgba(0,0,0,0.2); }}
        .grid {{ display: grid; grid-template-columns: repeat(auto-fit, minmax(250px, 1fr)); gap: 1rem; }}
        .stat-label {{ font-size: 0.8rem; text-transform: uppercase; letter-spacing: 1px; opacity: 0.7; }}
        .stat-value {{ font-size: 1.5rem; font-weight: bold; }}
        pre {{ background: #000; padding: 1rem; border-radius: 8px; overflow-x: auto; color: #fca5a5; font-size: 0.9rem; }}
        .ai-analysis {{ font-size: 1.1rem; border-left: 4px solid var(--accent); padding-left: 1.5rem; white-space: pre-wrap; }}
        .breadcrumb {{ padding: 0.5rem; border-left: 3px solid #475569; margin: 0.2rem 0; font-family: monospace; font-size: 0.85rem; display: flex; justify-content: space-between; }}
        .bc-CRITICAL, .bc-ERROR, .bc-FATAL {{ border-left-color: var(--danger); background: rgba(239, 68, 68, 0.1); }}
        .bc-WARN {{ border-left-color: #f59e0b; background: rgba(245, 158, 11, 0.1); }}
        .bc-INFO {{ border-left-color: var(--info); }}
        .tag {{ padding: 2px 8px; border-radius: 12px; font-size: 0.7rem; font-weight: bold; background: #334155; }}
        
        /* Charts */
        .chart-container {{ position: relative; height: 250px; width: 100%; }}
        .flex-charts {{ display: flex; gap: 1rem; flex-wrap: wrap; }}
        .chart-box {{ flex: 1; min-width: 300px; }}
        
        /* Tooltips */
        .tooltip {{ position: relative; display: inline-block; cursor: help; margin-left: 8px; color: var(--info); }}
        .tooltip .tooltiptext {{ visibility: hidden; width: 220px; background-color: #334155; color: #fff; text-align: center; border-radius: 6px; padding: 8px; position: absolute; z-index: 1; bottom: 125%; left: 50%; margin-left: -110px; opacity: 0; transition: opacity 0.3s; font-size: 0.8rem; font-weight: normal; box-shadow: 0 4px 6px rgba(0,0,0,0.3); pointer-events: none; }}
        .tooltip:hover .tooltiptext {{ visibility: visible; opacity: 1; }}
        .tooltip .tooltiptext::after {{ content: ""; position: absolute; top: 100%; left: 50%; margin-left: -5px; border-width: 5px; border-style: solid; border-color: #334155 transparent transparent transparent; }}
    </style>
</head>
<body>
    <div class="container">
        <div class="header">
            <div>
                <h1>🍋 Lemon Analysis</h1>
                <p>Automated Incident Report for {incident_id}</p>
            </div>
            <div style="text-align: right;">
                <div class="stat-label">Analysis Model</div>
                <div class="stat-value" style="font-size: 1rem; color: var(--accent);">{model}</div>
            </div>
        </div>

        <!-- KPI Grid -->
        <div class="grid">
            <div class="card">
                <div class="stat-label">Crash Reason</div>
                <div class="stat-value" style="color: var(--danger)">{reason}</div>
            </div>
            <div class="card">
                <div class="stat-label">Peak Memory (RSS)</div>
                <div class="stat-value" style="color: var(--info)">{mem_usage}</div>
            </div>
            <div class="card">
                <div class="stat-label">Impact</div>
                <div class="stat-value">{impact_level}</div>
            </div>
        </div>

        <div class="flex-charts">
            <div class="card chart-box">
                <h3>Breadcrumb Timeline <div class="tooltip">ⓘ<span class="tooltiptext">Visualizes the frequency of game events over time leading up to the crash. Useful for spotting spikes in activity.</span></div></h3>
                <div class="chart-container">
                    <canvas id="timelineChart"></canvas>
                </div>
            </div>
            <div class="card chart-box">
                <h3>Log Level Distribution <div class="tooltip">ⓘ<span class="tooltiptext">Breakdown of logs by severity. A high ratio of WARN/FATAL indicates instability.</span></div></h3>
                <div class="chart-container">
                    <canvas id="levelChart"></canvas>
                </div>
            </div>
        </div>

        <div class="card">
            <h2>🤖 AI Root Cause Analysis</h2>
            <div class="ai-analysis">{analysis}</div>
        </div>

        <div class="card">
            <h2>📜 Stack Trace</h2>
            <pre>{stacktrace}</pre>
        </div>

        <div class="card">
            <h2>🍞 Recent Breadcrumbs</h2>
            <div class="breadcrumbs-list">
                {breadcrumbs_html}
            </div>
        </div>
        
    </div>

    <script>
        // Data passed from Python
        const logLevels = {level_data}; 
        const timelineLabels = {timeline_labels};
        const timelineData = {timeline_data};

        // 1. Level Distribution Pie Chart
        new Chart(document.getElementById('levelChart'), {{
            type: 'doughnut',
            data: {{
                labels: Object.keys(logLevels),
                datasets: [{{
                    data: Object.values(logLevels),
                    backgroundColor: ['#3b82f6', '#22c55e', '#f59e0b', '#ef4444', '#7f1d1d'],
                    borderWidth: 0
                }}]
            }},
            options: {{
                responsive: true,
                maintainAspectRatio: false,
                plugins: {{ legend: {{ position: 'right', labels: {{ color: '#e2e8f0' }} }} }}
            }}
        }});

        // 2. Timeline Bar Chart (Volume of logs per bucket)
        new Chart(document.getElementById('timelineChart'), {{
            type: 'bar',
            data: {{
                labels: timelineLabels,
                datasets: [{{
                    label: 'Events',
                    data: timelineData,
                    backgroundColor: '#facc15',
                    borderRadius: 4
                }}]
            }},
            options: {{
                responsive: true,
                maintainAspectRatio: false,
                scales: {{
                    y: {{ grid: {{ color: '#334155' }}, ticks: {{ color: '#94a3b8' }} }},
                    x: {{ grid: {{ display: false }}, ticks: {{ display: false }} }}
                }},
                plugins: {{ legend: {{ display: false }} }}
            }}
        }});
    </script>
</body>
</html>
"""

# --- Providers (Simplified for brevity) ---
class LLMProvider:
    def complete(self, prompt): raise NotImplementedError

class OpenAIProvider(LLMProvider):
    def __init__(self, key, model): self.key, self.model = key, model
    def complete(self, prompt):
        req = urllib.request.Request("https://api.openai.com/v1/chat/completions", 
            data=json.dumps({"model": self.model, "messages": [{"role": "user", "content": prompt}]}).encode('utf-8'), 
            headers={"Authorization": f"Bearer {self.key}", "Content-Type": "application/json"}, method="POST")
        with urllib.request.urlopen(req) as res: return json.loads(res.read())['choices'][0]['message']['content']

class GeminiProvider(LLMProvider):
    def __init__(self, key, model): self.key, self.model = key, model
    def complete(self, prompt):
        req = urllib.request.Request(f"https://generativelanguage.googleapis.com/v1beta/models/{self.model}:generateContent?key={self.key}", 
            data=json.dumps({"contents": [{"parts": [{"text": prompt}]}]}).encode('utf-8'), 
            headers={"Content-Type": "application/json"}, method="POST")
        with urllib.request.urlopen(req) as res: return json.loads(res.read())['candidates'][0]['content']['parts'][0]['text']

class AnthropicProvider(LLMProvider):
    def __init__(self, key, model): self.key, self.model = key, model
    def complete(self, prompt):
        req = urllib.request.Request("https://api.anthropic.com/v1/messages", 
            data=json.dumps({"model": self.model, "max_tokens": 1024, "messages": [{"role": "user", "content": prompt}]}).encode('utf-8'), 
            headers={"x-api-key": self.key, "anthropic-version": "2023-06-01", "content-type": "application/json"}, method="POST")
        with urllib.request.urlopen(req) as res: return json.loads(res.read())['content'][0]['text']

class OllamaProvider(LLMProvider):
    def __init__(self, host, model): self.host, self.model = host, model
    def complete(self, prompt):
        req = urllib.request.Request(f"{self.host}/api/chat", 
            data=json.dumps({"model": self.model, "messages": [{"role": "user", "content": prompt}], "stream": False}).encode('utf-8'), 
            headers={"Content-Type": "application/json"}, method="POST")
        with urllib.request.urlopen(req) as res: return json.loads(res.read())['message']['content']

# --- Analysis Logic ---

def analyze_bundle(bundle_path: str, provider: LLMProvider, model_name: str):
    print(f"🍋 Analyzing bundle at: {bundle_path}")
    
    # 1. Load Files
    try:
        with open(os.path.join(bundle_path, "incident.json"), 'r') as f: incident = json.load(f)
        breadcrumbs = []
        if os.path.exists(os.path.join(bundle_path, "breadcrumbs.jsonl")):
            with open(os.path.join(bundle_path, "breadcrumbs.jsonl"), 'r') as f:
                for line in f: 
                    if line.strip(): breadcrumbs.append(json.loads(line))
        
        stacktrace = "No stacktrace found."
        st_path = os.path.join(bundle_path, "stacktrace.txt")
        if os.path.exists(st_path):
            with open(st_path, 'r') as f: stacktrace = f.read()

        env_info = {}
        if os.path.exists(os.path.join(bundle_path, "env.json")):
             with open(os.path.join(bundle_path, "env.json"), 'r') as f: env_info = json.load(f)

    except Exception as e:
        print(f"❌ Error loading bundle files: {e}")
        return

    # 2. Process Data for Charts
    # Process Levels
    level_counts = {}
    for b in breadcrumbs:
        l = b.get('level', 'UNKNOWN')
        level_counts[l] = level_counts.get(l, 0) + 1

    # Process Timeline (Buckets of 10% of total duration)
    timeline_labels = []
    timeline_data = []
    if len(breadcrumbs) > 2:
        start_ts = breadcrumbs[0]['ts']
        end_ts = breadcrumbs[-1]['ts']
        duration = end_ts - start_ts
        if duration > 0:
            buckets = [0] * 10
            for b in breadcrumbs:
                t = b['ts']
                idx = min(9, int(((t - start_ts) / duration) * 10))
                buckets[idx] += 1
            timeline_data = buckets
            timeline_labels = [f"{i*10}%" for i in range(10)]

    # Memory Stats format
    mem_kb = incident.get('resources', {}).get('max_rss_kb', 0)
    mem_str = f"{mem_kb / 1024:.2f} MB" if mem_kb else "N/A"

    # 3. Construct Prompt (JSON Mode)
    context_crumbs = breadcrumbs[-50:] 
    
    prompt = f"""
    You are an expert C++ SRE. Analyze this crash dump.
    
    METADATA:
    Reason: {incident.get('reason')}
    Memory Max RSS: {mem_str}
    OS: {env_info.get('os')}
    
    STACKTRACE:
    {stacktrace}
    
    RECENT LOGS:
    {json.dumps(context_crumbs, indent=2)}
    
    INSTRUCTIONS:
    Analyze the crash and return a Strictly Valid JSON object (no markdown formatting, no backticks) with this structure:
    {{
      "classification": "One of [BUG, ANOMALY, RESOURCE_EXHAUSTION]",
      "confidence": "High / Medium / Low",
      "root_cause_summary": "One sentence summary of what went wrong.",
      "detailed_analysis": "3-4 sentences explaining the sequence of events leading to the crash.",
      "recommended_fix": "Specific code changes or actions to resolve the issue."
    }}
    """

    print("🤖 Sending to LLM...")

    try:
        raw_analysis = provider.complete(prompt)
        print("✅ Analysis Complete.")
        
        # Cleanup potential markdown wrapping (```json ... ```)
        cleaned_json = raw_analysis.replace("```json", "").replace("```", "").strip()
        
        try:
            ai_data = json.loads(cleaned_json)
        except json.JSONDecodeError:
            # Fallback if LLM fails to speak JSON
            ai_data = {{
                "classification": "UNKNOWN",
                "confidence": "Low",
                "root_cause_summary": "LLM returned unstructured text.",
                "detailed_analysis": raw_analysis,
                "recommended_fix": "N/A"
            }}

        # 4. Generate Structured HTML Report
        bc_html = ""
        for b in reversed(context_crumbs): # Show newest first
            lvl = b.get('level', 'INFO')
            category = b.get('category', 'gen')
            msg = b.get('message', '')
            ts = b.get('ts', 0)
            bc_html += f'<div class="breadcrumb bc-{lvl}"><span class="tag">{lvl}</span> <span>{msg}</span> <span style="opacity:0.5; font-size:0.75rem">{ts}</span></div>\n'

        # Classify impact
        impact = ai_data.get("classification", "UNKNOWN")
        
        # Build Table HTML for AI Section
        analysis_html = f"""
        <table style="width:100%; border-collapse: collapse; margin-top: 10px;">
            <tr style="border-bottom: 1px solid #334155;">
                <td style="padding: 10px; width: 20%; color: var(--accent); font-weight: bold;">Root Cause</td>
                <td style="padding: 10px;">{ai_data.get('root_cause_summary')}</td>
            </tr>
            <tr style="border-bottom: 1px solid #334155;">
                <td style="padding: 10px; width: 20%; color: var(--accent); font-weight: bold;">Analysis</td>
                <td style="padding: 10px;">{ai_data.get('detailed_analysis')}</td>
            </tr>
            <tr>
                <td style="padding: 10px; width: 20%; color: var(--success); font-weight: bold;">Fix Recommendation</td>
                <td style="padding: 10px; font-family: monospace; background: rgba(0,0,0,0.2);">{ai_data.get('recommended_fix')}</td>
            </tr>
        </table>
        """

        html_content = HTML_TEMPLATE.format(
            incident_id=incident.get('incident_id', 'unknown'),
            reason=incident.get('reason', 'unknown'),
            model=model_name,
            mem_usage=mem_str,
            impact_level=impact,
            analysis=analysis_html, # Now structured table
            stacktrace=stacktrace,
            breadcrumbs_html=bc_html,
            level_data=json.dumps(level_counts),
            timeline_labels=json.dumps(timeline_labels),
            timeline_data=json.dumps(timeline_data)
        )
        
        report_path = os.path.join(bundle_path, "report.html")
        with open(report_path, "w") as f:
            f.write(html_content)
            
        print(f"\nExample Report generated: {report_path}")
        if sys.platform == 'darwin':
             os.system(f"open {report_path}")

    except Exception as e:
        print(f"❌ LLM Request Failed: {e}")

if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("bundle")
    parser.add_argument("--key")
    parser.add_argument("--provider")
    parser.add_argument("--model")
    parser.add_argument("--host")
    args = parser.parse_args()
    
    config = load_config()
    provider_name = args.provider or config.get("provider", "openai")
    api_key = args.key or config.get("api_key") or os.environ.get("LLF_API_KEY")
    model_name = args.model or config.get("model")

    provider = None
    if provider_name == "openai": provider = OpenAIProvider(api_key, model_name or "gpt-4o")
    elif provider_name == "gemini": provider = GeminiProvider(api_key, model_name or "gemini-1.5-flash")
    elif provider_name == "anthropic": provider = AnthropicProvider(api_key, model_name or "claude-3-haiku-20240307")
    elif provider_name == "ollama": provider = OllamaProvider(args.host or config.get("ollama_host"), model_name or "llama3")
    
    if provider:
        analyze_bundle(args.bundle, provider, f"{provider_name}:{model_name}")
    else:
        print("❌ Unknown provider")
