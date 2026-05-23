import cv2
import requests
import time
from ultralytics import YOLO


ESP32_IP = "192.168.1.10"
ESP32_URL = f"http://{ESP32_IP}/traffic"

# Load YOLO model
model = YOLO("yolov8n.pt")

VEHICLE_CLASSES = [2, 3, 5, 7]
CONFIDENCE_THRESHOLD = 0.5

video_sources = {

    "north": "north.mp4",
    "south": "south.mp4",
    "east":  "east.mp4",
    "west":  "west.mp4"
}

caps = {}

for direction, path in video_sources.items():

    cap = cv2.VideoCapture(path)

    if not cap.isOpened():

        print(f"Cannot open video: {path}")
        exit()

    caps[direction] = cap

waiting_times = {

    "north": 0,
    "south": 0,
    "east": 0,
    "west": 0
}

def countVehicles(frame):

    results = model(frame, verbose=False)

    vehicle_count = 0

    for result in results:

        for box in result.boxes:

            cls = int(box.cls[0])

            confidence = float(box.conf[0])

            # Count only vehicles
            if cls in VEHICLE_CLASSES and confidence > CONFIDENCE_THRESHOLD:

                vehicle_count += 1

    return vehicle_count

while True:

    traffic_data = {}

    print("  ============= SMART TRAFFIC ANALYSIS =============\n")

    # Analyze all roads
    for direction, cap in caps.items():

        ret, frame = cap.read()

        # Restart video if ended
        if not ret:

            cap.set(cv2.CAP_PROP_POS_FRAMES, 0)

            ret, frame = cap.read()

        # Count vehicles
        vehicle_count = countVehicles(frame)

        # Current waiting time
        waiting_time = waiting_times[direction]


        priority_score = (vehicle_count * 2) + waiting_time

        traffic_data[direction] = {

            "vehicles": vehicle_count,
            "waiting": waiting_time,
            "priority": priority_score
        }

        print(f"{direction.upper()}")
        print(f"Vehicles     : {vehicle_count}")
        print(f"Waiting Time : {waiting_time} sec")
        print(f"Priority     : {priority_score}")
        print()

    selected_direction = max(

        traffic_data,

        key=lambda x: traffic_data[x]["priority"]
    )

    print("GREEN SIGNAL:", selected_direction.upper())

    selected_vehicle_count = traffic_data[selected_direction]["vehicles"]

    # Green timing based on traffic density
    green_time = max(5, min(selected_vehicle_count * 2, 30))

    print(f"\nGreen Signal Duration: {green_time} seconds")

    try:

        response = requests.get(

            ESP32_URL,

            params={
                "direction": selected_direction
            },

            timeout=5
        )

        print("\nESP32 Response:", response.text)

    except Exception as e:

        print("\nESP32 Communication Error:", e)

    for direction in waiting_times:

        # Reset waiting time for selected road
        if direction == selected_direction:

            waiting_times[direction] = 0

        # Increase waiting time for others
        else:

            waiting_times[direction] += green_time

    # Wait before next traffic cycle
    time.sleep(green_time)