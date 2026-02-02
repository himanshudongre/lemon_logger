import sys
import os
import json
import traceback
import time
import uuid
from datetime import datetime

class LemonLastHelper:
    def __init__(self, output_dir="./llf_bundles"):
        self.output_dir = output_dir

    def capture_exception(self, exc_type, exc_value, exc_traceback):
        # Create output dir
        ts = datetime.utcnow().strftime("%Y%m%d_%H%M%S")
        bundle_path = os.path.join(self.output_dir, ts)
        os.makedirs(bundle_path, exist_ok=True)
        
        # 1. incident.json
        incident = {
            "incident_id": str(uuid.uuid4()),
            "timestamp_utc": datetime.utcnow().isoformat() + "Z",
            "reason": "uncaught_exception",
            "summary_human": f"Python Exception: {str(exc_value)}",
            "severity": "error",
            "signature": {
                "kind": "crash",
                "signature_id": str(hash(str(exc_type))) # simple hash
            },
            "artifacts": {
                "bundle_format": "dir",
                "bundle_path": bundle_path,
                "files": []
            }
        }
        
        with open(os.path.join(bundle_path, "incident.json"), "w") as f:
            json.dump(incident, f, indent=4)
            
        # 2. stacktrace.txt
        tb_lines = traceback.format_exception(exc_type, exc_value, exc_traceback)
        with open(os.path.join(bundle_path, "stacktrace.txt"), "w") as f:
            f.writelines(tb_lines)
            
        # 3. env.json
        env = {
            "platform": sys.platform,
            "version": sys.version
        }
        with open(os.path.join(bundle_path, "env.json"), "w") as f:
            json.dump(env, f, indent=4)
            
        print(f"Lemon Logger: Captured exception bundle to {bundle_path}")

    @staticmethod
    def install():
        helper = LemonLastHelper()
        sys.excepthook = helper.capture_exception

if __name__ == "__main__":
    # Test
    LemonLastHelper.install()
    print("Simulating python failure...")
    raise ValueError("This is a test exception for Lemon Logger")
