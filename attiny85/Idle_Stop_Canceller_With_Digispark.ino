/*
アイドリングストップキャンセラー
・For ATTiny85 Internal Clock 8MHz
・ATQ209 DC5V_Relay
*/
unsigned long previousMillis = 0;         // 最後に処理を行った時間
unsigned long interval = 11000;           // 11秒
unsigned long waitTime = 30000;           // 30秒
bool actionDone = false;                  // 一度だけ実行するためのフラグ

void setup()
{
  pinMode(4, OUTPUT);                     // リレー接続端子
  pinMode(1, OUTPUT);                     // ボード上のLED

  // 実行までLEDを明滅させる
  for (int i = 0; i < 5; i++) {

  for (int brightness = 0; brightness <= 255; brightness++) {
    analogWrite(1, brightness);           // PWM による明るさ調整
    delay(10);                            // 少し待つ
  }
  delay(40);                              // 40ms

  for (int brightness = 255; brightness >= 0; brightness--) {
    analogWrite(1, brightness);           // PWM による明るさ調整
    delay(10);                            // 少し待つ
  }
  delay(40);                              // 40ms
  }
}
void loop()
{
  unsigned long currentMillis = millis(); // 現在の時間を取得

  // 11秒を超えたら一度だけリレーとLEDを500ms ONにする
  if (currentMillis - previousMillis >= interval && !actionDone) { 
    digitalWrite(4, HIGH);                // リレーON
    digitalWrite(1, HIGH);                // LED_ON
    delay(500);                           // 500ms ON
    digitalWrite(4, LOW);                 // リレーOFF
    digitalWrite(1, LOW);                 // LED_OFF
    
    actionDone = true;                    // 一度実行したのでフラグを立てる
    previousMillis = currentMillis;       // 最後の実行時刻を更新
  }

  // タイムカウントが30秒を超えたら待機状態へ
  if (currentMillis - previousMillis >= waitTime) {
    while (true) {
      // ここで待機状態にする（動作しない）
    }
  }
}
