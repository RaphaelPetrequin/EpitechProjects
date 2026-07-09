##
## EPITECH PROJECT, 2025
## R-Type
## File description:
## SystemPerfChecker
##

from os import path, makedirs

LOG_FILE_PATH = "client.perf.log"

class FrameData:
    def __init__(self, scene=None):
        self.system_times = {}
        self.total_time = 0.0
        self.scene = scene
    
    def add_system_time(self, system_name, time_ms):
        self.system_times[system_name] = time_ms
        self.total_time += time_ms

def graph_data(frames, title='System Performance per Frame', systemName=None, line=False, lineY=0):
    import matplotlib.pyplot as plt
    import numpy as np

    num_frames = len(frames)
    colors = ['red' if (time > lineY and line) else 'royalblue' for time in frames]

    x = np.arange(num_frames)

    plt.figure(figsize=(14, 6))

    plt.bar(x, frames, color=colors, label=f'TOTAL ({systemName})' if systemName else 'TOTAL', linewidth=2)

    # Labels and formatting
    plt.xlabel('Frame Index')
    plt.ylabel('Time (ms)')
    plt.title(title)
    plt.legend(loc='upper right', bbox_to_anchor=(1.15, 1.0))

    if line:
        plt.axhline(y=lineY, color='r', linestyle='--', label=f'Threshold ({lineY} ms)')
        plt.legend(loc='upper right', bbox_to_anchor=(1.15, 1.0))

    # Auto scale Y axis nicely
    max_time = max(frames) if frames else 0
    plt.ylim(0, max_time * 1.1 if max_time > 0 else 1)

    plt.savefig("graphs/" + title.replace(" ", "_") + ".png", dpi=300)
    plt.close()

def camembert_data(frames, title='System Time Distribution'):
    import matplotlib.pyplot as plt

    system_totals = {}
    for frame in frames:
        for system, time in frame.system_times.items():
            system_totals[system] = system_totals.get(system, 0.0) + time

    systems = list(system_totals.keys())
    times = list(system_totals.values())

    plt.figure(figsize=(8, 8))
    plt.pie(times, labels=systems, autopct='%1.1f%%', startangle=140)
    plt.title('Total Time Distribution Across Systems')
    plt.savefig(f'graphs/camembert/{title}.png', dpi=300)
    plt.close()


def graph_data_by_scene(frames):
    import matplotlib.pyplot as plt
    from collections import defaultdict

    unique_systems = set()
    for frame in frames:
        unique_systems.update(frame.system_times.keys())
    unique_systems = sorted(unique_systems)
    data_for_system = defaultdict(list)
    for frame in frames:
        for system in unique_systems:
            data_for_system[system].append(frame.system_times.get(system, 0.0))
    for system in unique_systems:
        graph_data(data_for_system[system], title=f'System_performance_per_Frame[System:{system}]', systemName=system)

def main():
    if not path.exists("graphs"):
        makedirs("graphs")
    if not path.exists("graphs/camembert"):
        makedirs("graphs/camembert")
    if not path.exists(LOG_FILE_PATH):
        print(f"Log file '{LOG_FILE_PATH}' does not exist.")
        return
    with open(LOG_FILE_PATH, 'r') as file:
        lines = file.readlines()
        if not lines:
            print("Log file is empty.")
            return
        frames = []
        current_frame = None
        sceneId = None
        total_frame_duration = []
        for line in lines:
            line = line.strip()
            if line.find("[START_FRAME]") != -1:
                current_frame = FrameData(sceneId)
            elif line.find("[DURATION]") != -1:
                duration = line.split("[DURATION] ", 1)[1].strip()
                total_frame_duration.append(float(duration.replace(" ms", "")))
                continue
            elif line.find("[END_FRAME]") != -1:
                if current_frame:
                    frames.append(current_frame)
                    current_frame = None
            elif line.find("[SWITCH]") != -1:
                sceneId = line.split(":", 1)[1].strip()
            elif current_frame and ':' in line:
                try:
                    line = line.strip().split("[DEBUG] System ", 1)[1].strip().replace("[", "").replace("]", "")
                    system_name, time_str = line.split(':', 1)
                    for char in system_name:
                        if char in '0123456789':
                            system_name = system_name.replace(char, '')
                    time_str = time_str.replace("ms", "").strip()
                    time_ms = float(time_str)
                    current_frame.add_system_time(system_name.strip(), time_ms)
                except ValueError:
                    print(f"Malformed line: {line}")
                except IndexError:
                    print(f"Malformed line: {line}")
        if frames:
            graph_data_by_scene(frames)
            for i in range(0, len(frames), 600): # 600 frames per camembert (10s at 60fps)
                camembert_data(frames[i:i + 600], title=f'Frame_{i // 600}')
        if total_frame_duration:
            graph_data(total_frame_duration, title='Total_Frame_Duration', line=True, lineY=16.67) # 16.67ms for 60fps

if __name__ == "__main__":
    main()