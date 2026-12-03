import serial
import streamlit as st
import streamlit.components.v1 as components
#接続の安定に必要かも
import time
 
st.title("角度制御パネル")
 
 
@st.cache_resource
 
#シリアルポートの初期化
def get_serial_connection():
    
    ser = serial.Serial('COM3', 115200, timeout=1)
    time.sleep(2)
    return ser
ser = get_serial_connection()
 
slider = components.declare_component(
    "slider_component",
    path="./slider_component"
)
 
 
#通信できている場合のみ実行
if ser and ser.is_open:
    try:
        slider = components.declare_component(
           "slider_component",
           path="./slider_component"
        )
        value = slider(default={"slider1": 0, "slider2": 0})
        num1 = value["slider1"]
        num2 = value["slider2"]
        #バックスラッシュがなぜか￥に、、、
        data = f"{num1:03d}{num2:03d}"
        #ser.write(b"str(data).encode()\n")
        ser.write(str(data).encode())
        st.success(f"角度を{num1}度, {num2}度で送信しました。") 
        #x = {x_motion}, y = {y_motion}を上に代入してもよい
    except Exception as e:
        st.error(f"送信に失敗しました。: {e}")
else:
    st.error("接続失敗。接続を確認してください。")
