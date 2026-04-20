import socket
from PyQt5.QtWidgets import QApplication, QWidget, QVBoxLayout, QPushButton, QTextEdit
from PyQt5.QtCore import QTimer

PICO_IP = "192.168.4.1"
PORT = 5005

sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock.bind(("0.0.0.0", PORT))
sock.setblocking(False)

# ---------- GUI ----------
app = QApplication([])

win = QWidget()
layout = QVBoxLayout()

log = QTextEdit()
log.setReadOnly(True)

def send(cmd):
    sock.sendto(cmd.encode(), (PICO_IP, PORT))
    log.append(f"TX: {cmd}")

btn_rdy = QPushButton("RDY")
btn_rdy.clicked.connect(lambda: send("rdy"))

btn_sensor = QPushButton("SENSOR")
btn_sensor.clicked.connect(lambda: send("sen"))

btn_stop = QPushButton("STOP")
btn_stop.clicked.connect(lambda: send("stp"))

layout.addWidget(btn_rdy)
layout.addWidget(btn_sensor)
layout.addWidget(btn_stop)
layout.addWidget(log)

win.setLayout(layout)
win.show()

# ---------- RX polling (bez threadów!) ----------
def poll_udp():
    try:
        while True:
            data, _ = sock.recvfrom(2048)
            msg = data.decode(errors="ignore")
            log.append(f"RX: {msg}")
    except BlockingIOError:
        pass

timer = QTimer()
timer.timeout.connect(poll_udp)
timer.start(50)  # co 50 ms

app.exec_()