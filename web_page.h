#ifndef WEB_PAGE_H
#define WEB_PAGE_H

String WEB_PAGE = R"rawliteral(
<!DOCTYPE HTML>
<html>
<head>
  <title>Jarvis-C3</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <link rel="icon" href="data:,">
  <style>
    html {
        font-family: Arial;
        display: inline-block;
        text-align: center;
    }
    h1 {
        font-size: 2.0rem;
    }
    p {
        font-size: 1.5rem;
    }
    .button {
        display: inline-block;
        background-color: #4CAF50;
        border: none; 
        border-radius: 4px;
        color: white;
        padding: 16px 40px;
        text-decoration: none;
        font-size: 30px;
        margin: 2px;
        cursor: pointer;
    }
    .output {
        margin-top: 20px;
        padding: 10px;
        background: #222;
        color: #fff;
        border-radius: 10px;
    }
  </style>
</head>
<body>
  <h1>Jarvis-C3</h1>
  <p>Control your Jarvis-C3 from here.</p>
  <button class="button" onclick="sendcmd('led on')">LED On</button><br>
  <button class="button" onclick="sendcmd('led off')">LED Off</button><br>
  <button class="button" onclick="sendcmd('blink')">Blink</button><br>
  <button class="button" onclick="startListening()">Start Listening</button><br>
  <div id="output" class="output">Ready....</div>

    <script>
        function sendcmd(cmd) {
        fetch('/command?cmd=' + encodeURIComponent(cmd))
            .then(response => response.text())
            .then(data => {
            document.getElementById('output').innerText = data;
            });
        }

        function startListening() {
            const SpeechRecognition = window.SpeechRecognition || window.webkitSpeechRecognition;
            if (!SpeechRecognition) {
                alert('Speech Recognition not supported in this browser.');
                return;
            }
            const recognition = new SpeechRecognition();
            recognition.lang = 'en-US';
            recognition.start();
            recognition.onresult = function(event) {
                let text = event.results[0][0].transcript;
                document.getElementById('output').innerText = 'You said: ' + text;
                sendcmd(text);
            };
        }
    </script>
</body>
</html>
)rawliteral";

#endif
