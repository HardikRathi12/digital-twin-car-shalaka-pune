# -*- coding: utf-8 -*-
"""
Created on Tue Jun  4 12:15:08 2024

@author: aryak
"""

import threading
import serial
import random
import time
from tkinter import *
import socket


ESP32_IP = "192.168.1.36"
ESP32_PORT = 80

running =True
x1=None
x2=None
#functions_to_extract_numbers
def ext():
    clientid=client_input.get()
    print('The client id is: ',clientid)
    sensorid = sensor_input.get()
    print('The input is: ', sensorid)
    maxvalue = max_input.get()
    print('The max value is: ', maxvalue)
    real_max = int(maxvalue)
    minvalue = min_input.get()
    print('The min value is: ', minvalue)
    real_min = int(minvalue)
    deltavalue = delta_input.get()
    print('The delta value is: ', deltavalue)
    real_delta=int(deltavalue)
    freq = freq_input.get()
    print('The time interval is: ', freq, 's')
    real_freq = int(freq)
    #generating_part
    def assign_sign(number):
        sign=random.choice(['+','-'])
        signed_number=f"{sign}{number}"
        return signed_number
    previous_number=random.randint(real_min, real_max)
    global running
    global x1
    global x2
    while running:
        number = real_delta
        signed_number = assign_sign(number)
        delta_main = int(signed_number)
        random_number = previous_number + delta_main
        if random_number>real_max:
            break
        if random_number<real_min:
            break
        print(random_number)
       
        def send_data(data):
           with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
                s.connect((ESP32_IP, ESP32_PORT))
                s.sendall(data.encode())
                response = s.recv(1024)
                print('Received', repr(response))

        if __name__ == "__main__":
           #while True:
            # data_to_send = input("Enter data to send to ESP32: ")
             send_data(str(random_number))
             print("hj")
             time.sleep(1)

        
        previous_number = random_number
        x1=previous_number
        x2=delta_main
        time.sleep(real_freq)

def start1():
    tt = threading.Thread(target = ext)
    tt.start()
    global running
    running=True

def stop():
    global running
    running=False
def wow():
    global x1
    global x2
    while x1>0:
       x1=x1-0.1*x1
       x1=round(x1)
       if x1>5:
           print('Fault value: ',x1)
       else:
           x1 = 0
           print('Fault value: ',x1)
    global running
    running=False
 


root= Tk()
root.geometry(('700x600'))
root.title('Data Simulation')
root.configure(bg='light blue')
#title_data_simulator
text_label=Label(root,text='DATA SIMULATOR', fg='black', bg='light blue')
text_label.pack(pady=(10,10))
text_label.configure(font='complex')
#client_id
client_label=Label(root, text='Client Id: ',fg='black', bg='light blue')
client_label.place(x=50,y=50)
client_label.configure(font='complex')
#client_id_input
client_input=Entry(root,width=50)
client_input.place(x=200,y=56)
#sensor_type
sensortype_label=Label(root, text='Car Data: ',fg='black', bg='light blue')
sensortype_label.place(x=50,y=100)
sensortype_label.configure(font='complex')
#dropdown
options=StringVar()
dropdown=OptionMenu(root, options, 'Engine RPM', 'Car Speed', 'Throttle', 'Fuel pressure', 'Engine coolant temp','Engine oil Temp')
dropdown.place(x=240,y=106)
#sensor_id
sensor_label=Label(root, text='Input: ',fg='black', bg='light blue')
sensor_label.place(x=50,y=150)
sensor_label.configure(font='complex')
#sensor_id_input
sensor_input=Entry(root,width=50)
sensor_input.place(x=200,y=156)
#values
value_label=Label(root, text='Values',fg='black', bg='light blue')
value_label.pack(pady=150)
value_label.configure(font='complex')
#max
max_label=Label(root, text='Max: ',fg='black', bg='light blue')
max_label.place(x=50,y=250)
max_label.configure(font='complex')
#max_value
max_input=Entry(root,width=10)
max_input.place(x=115,y=256)
#min
min_label=Label(root, text='Min: ',fg='black', bg='light blue')
min_label.place(x=250,y=250)
min_label.configure(font='complex')
#min_value
min_input=Entry(root,width=10)
min_input.place(x=315,y=256)
#delta
delta_label=Label(root, text='Delta: ',fg='black', bg='light blue')
delta_label.place(x=450,y=250)
delta_label.configure(font='complex')
#delta_value
delta_input=Entry(root,width=10)
delta_input.place(x=535,y=256)
#freq
freq_label=Label(root, text='Sampling time (seconds): ',fg='black', bg='light blue')
freq_label.place(x=50,y=320)
freq_label.configure(font='complex')
#freq_value
freq_input=Entry(root,width=10)
freq_input.place(x=450,y=326)
#start_button
startbtn=Button(root, text='START',fg='black', bg='light green',command=start1)
startbtn.place(x=200,y=400)
startbtn.configure(font='complex')
#stop_button
stopbtn=Button(root, text='STOP',fg='white', bg='red',command=stop)
stopbtn.place(x=400,y=400)
stopbtn.configure(font='complex')
#fault_button
faultbtn=Button(root, text='Simulate crash',bg='yellow', fg='black',command=wow)
faultbtn.place(x=240,y=500)
faultbtn.configure(font='complex')





root.mainloop()