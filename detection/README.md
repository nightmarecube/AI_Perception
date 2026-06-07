# YOLOv8 Victim Detection

## Model
- Architecture: YOLOv8n
- Classes: Lying_Person, Person
- mAP50: 97.6% (Lying_Person: 99.5%)
- Model size: 6.2MB

## Train
```bash
source ~/yolov8_env/bin/activate
python3 train_yolo.py
```

## Evaluate
```bash
source ~/yolov8_env/bin/activate
python3 evaluate_yolo.py
```

## Run ROS 2 Node
```bash
source /opt/ros/humble/setup.bash
source ~/yolov8_env/bin/activate
python3 yolo_ros2_node.py
```
