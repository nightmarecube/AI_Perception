#!/usr/bin/env python3
"""Evaluate YOLOv8 model on test dataset and run inference on sample images."""
from ultralytics import YOLO
import glob

model = YOLO('/home/nmcube/runs/detect/fallen_person_detector/weights/best.pt')

# Evaluate on test set
print("=== Validation Results ===")
metrics = model.val()
print(f"mAP50:          {metrics.box.map50:.3f}")
print(f"mAP50-95:       {metrics.box.map:.3f}")

# Run on test images
print("\n=== Test Image Detections ===")
test_images = glob.glob('/home/nmcube/fallen-person-1/test/images/*.jpg')[:5]
for i, img_path in enumerate(test_images):
    results = model(img_path, conf=0.5)
    results[0].save(f'/home/nmcube/test_result_{i}.jpg')
    for box in results[0].boxes:
        name = model.names[int(box.cls)]
        conf = float(box.conf)
        print(f'  {name}: {conf:.2f}')
