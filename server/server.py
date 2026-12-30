import serial
from flask import Flask, render_template
from flask_socketio import SocketIO
import threading

app = Flask(__name__)
socketio = SocketIO(app)
ser = serial.Serial('COM4', 115200)

def read_gps():
    while True:
        line = ser.readline().decode('utf-8', errors='ignore').strip()
        socketio.emit('gps_data', {'data': line})

@app.route ('/')
def index():
    return render_template('index.html')

if __name__ == '__main__':
    thread = threading.Thread(target=read_gps)
    thread.daemon = True 
    thread.start()
    socketio.run(app, host='0.0.0.0', port = 5000)
