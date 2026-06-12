"""
Filename: main.py
Description: Core interface launching sequential multi-scenario air quality telemetry data logs.
"""

import time
from python_simulation.simulator_engine import EnvironmentalDataPipeline

def execute_system_pipeline():
    print("====================================================================")
    print("Launching IoT Data Analytics & Multi-Scenario Sim Pipelines...")
    print("====================================================================\n")
    
    data_engine = EnvironmentalDataPipeline()
    
    # Run historical validation sequences
    evaluation_track = [
        ("Normal", 3),
        ("Moderate Pollution", 3),
        ("Gas Leakage/Smoke", 3),
        ("Hazardous", 3)
    ]
    
    for scenario_profile, execution_limit in evaluation_track:
        print(f"\n[SCENARIO SWITCH] Injecting Context Parameters for: {scenario_profile}")
        print("-" * 65)
        for _ in range(execution_limit):
            data_row = data_engine.generate_scenario_telemetry(scenario=scenario_profile)
            data_engine.log_record(data_row)
            time.sleep(0.2) # Rapid execution pacing
            
    print("\n" + "=" * 65)
    print("Running Reporting & Analytical Engine Formats...")
    print("=" * 65)
    data_engine.generate_plots()
    data_engine.compile_text_report()
    print("\n[SUCCESS] Local directory data structure setup complete. Ready for GitHub push!")

if __name__ == "__main__":
    execute_system_pipeline()