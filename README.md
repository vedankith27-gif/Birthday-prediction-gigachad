Birthday Predictor & Calculator computes an estimated birth year, current age, and age next year.

The calculator is written in C. GitHub Pages publishes the HTML page together with the C calculator compiled to WebAssembly whenever changes are pushed to `main`.

## Run locally and share over Wi-Fi

The C server lets you open the site on your device and other devices on the same Wi-Fi network.

1. Install a C compiler if needed. On Android with Termux, run `pkg install clang`.
2. In this repository folder, compile the server:

   ```sh
   clang -Wall -Wextra -O2 birthday_server.c the_birthday_predicting_and_date_caluclator.c -o birthday_server
   ```

   On Linux or macOS, you can use `gcc` instead of `clang`.
3. Start it with `./birthday_server` and leave it running.
4. Open `http://localhost:8080` on that device. To share it with friends on the same Wi-Fi, give them your device's local IP address in the form `http://YOUR-DEVICE-IP:8080`.

The device and your friends' devices must be on the same Wi-Fi network. The GitHub Pages link is the public version that friends can open from anywhere:
https://vedankith27-gif.github.io/Birthday-prediction-gigachad/
