#ifndef INDEX_HTML_H
#define INDEX_HTML_H

const char MAIN_page[] PROGMEM = R"=====(
<!DOCTYPE html>
<html>
<head>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <meta charset="UTF-8">
    <title>ESP8266 Control Panel</title>
    <style>
        body { font-family: Arial, sans-serif; text-align: center; margin: 0; padding: 20px; background-color: #f4f4f9; }
        .card { background: white; padding: 20px; border-radius: 10px; box-shadow: 0 4px 8px rgba(0,0,0,0.1); max-width: 400px; margin: 0 auto 20px; }
        h1, h2 { color: #333; }
        input[type="text"], input[type="password"] { width: 90%; padding: 10px; margin: 10px 0; border: 1px solid #ccc; border-radius: 5px; }
        button { padding: 10px 20px; font-size: 16px; margin: 5px; cursor: pointer; border: none; border-radius: 5px; color: white; width: 100px; }
        .btn-on { background-color: #4CAF50; }
        .btn-off { background-color: #f44336; }
        .btn-auto { background-color: #2196F3; }
        .btn-submit { background-color: #ff9800; width: 95%; margin-top: 10px; }
        .temp-display { font-size: 48px; color: #e91e63; font-weight: bold; margin: 10px 0; }
    </style>
</head>
<body>

    <div class="card">
        <h2>🌡️ Nhiệt độ</h2>
        <div class="temp-display" id="tempValue">-- &deg;C</div>
    </div>

    <div class="card">
        <h2>💡 Điều khiển LED</h2>
        <p>
            <strong>LED 2:</strong><br>
            <button class="btn-on" onclick="sendCmd('/led/set?pin=2&state=on')">ON</button>
            <button class="btn-off" onclick="sendCmd('/led/set?pin=2&state=off')">OFF</button>
            <button class="btn-auto" onclick="sendCmd('/led/set?pin=2&state=auto')">AUTO</button>
        </p>
        <p>
            <strong>LED 5:</strong><br>
            <button class="btn-on" onclick="sendCmd('/led/set?pin=5&state=on')">ON</button>
            <button class="btn-off" onclick="sendCmd('/led/set?pin=5&state=off')">OFF</button>
        </p>
    </div>

    <div class="card">
        <h2>📶 Kết nối WiFi</h2>
        <form onsubmit="connectWiFi(event)">
            <input type="text" id="ssid" placeholder="Tên WiFi (SSID)" required><br>
            <input type="password" id="pass" placeholder="Mật khẩu WiFi"><br>
            <button type="submit" class="btn-submit">Kết nối</button>
        </form>
    </div>

    <script>
        function sendCmd(url) {
            fetch(url + '&t=' + new Date().getTime(), { cache: 'no-store' })
                .then(res => res.text())
                .then(txt => console.log(txt));
        }

        function connectWiFi(e) {
            e.preventDefault();
            let ssid = document.getElementById('ssid').value;
            let pass = document.getElementById('pass').value;
            fetch('/config_wifi', {
                method: 'POST',
                headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
                body: 'ssid=' + encodeURIComponent(ssid) + '&pass=' + encodeURIComponent(pass)
            }).then(res => res.text()).then(txt => alert(txt));
        }

        // Lấy nhiệt độ mỗi 2 giây
        setInterval(() => {
            fetch('/sensor')
                .then(res => res.json())
                .then(data => {
                    document.getElementById('tempValue').innerHTML = data.temperature + ' &deg;C';
                }).catch(err => console.log(err));
        }, 2000);
    </script>
</body>
</html>
)=====";

#endif
