#!/usr/bin/env python3
"""Visualize SLAM trajectory and victim detections on 2D map."""
import numpy as np, json, matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt

traj = np.loadtxt('/home/nmcube/KeyFrameTrajectory.txt')
with open('/home/nmcube/victim_locations.json') as f:
    victims = json.load(f)

fig, ax = plt.subplots(figsize=(10, 8))
ax.plot(traj[:,1], traj[:,2], 'b-o', markersize=2, label='Camera trajectory')
ax.scatter([v['x'] for v in victims], [v['y'] for v in victims],
           c='red', s=150, marker='*', zorder=5, label='Victim detections')
ax.set_title(f'VI-SLAM Map with Victim Localizations\n({len(traj)} keyframes, {len(victims)} detections)')
ax.set_xlabel('X (m)'); ax.set_ylabel('Y (m)')
ax.legend(); ax.grid(True, alpha=0.3)
plt.savefig('/home/nmcube/map_with_victims.png', dpi=150, bbox_inches='tight')
print('Saved map_with_victims.png')
