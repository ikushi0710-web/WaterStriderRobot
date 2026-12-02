import serial
import streamlit as st
 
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
 
#スライダーで角度コントロール
num1 = st.slider("角度を選択", min_value = 0, max_value = 180, value = 0)
num2 = st.slider("角度を選択", min_value = 0, max_value = 180, value = 0, key="num2")

#可動域
#x_motion = st.slider("xの範囲", min_value = -130, max_value = 130, value = 0)
#y_motion = st.slider("yの範囲", min_value = -45, max_value = 45, value = 0)
 
 
#通信できている場合のみ実行
if ser and ser.is_open:
    try:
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