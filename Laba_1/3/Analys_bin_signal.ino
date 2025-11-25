
//из binary в char

//void setup() {
//  Serial.begin(9600); // Инициализация Serial порта
//}
//
//void loop() {
//  if (Serial.available() >= 8) { // Проверка наличия достаточного количества данных в Serial порту
//    char binary_data[9]; // Создание массива для хранения двоичных данных (8 бит + завершающий нулевой символ)
//    Serial.readBytes(binary_data, 8); // Чтение 8 бит из Serial порта
//    binary_data[8] = '\0'; // Установка завершающего нулевого символа
//
//    char char_data = 0; // Инициализация переменной для хранения ASCII символов
//
//    for (int i = 0; i < 8; i++) { // Преобразование двоичных данных в ASCII символы
//      char_data |= (binary_data[i] - '0') << (7 - i); // Сдвиг и объединение битов
//    }
//
//    Serial.println(char_data); // Вывод ASCII символа в Serial порт
//  }
//}




void setup() {
  Serial.begin(9600); // Инициализация Serial порта
}

void loop() {
  static String input; // Переменная для хранения ввода
  if (Serial.available()) { // Проверка наличия данных в Serial порту
    char char_data = Serial.read(); // Считывание символа из Serial порта

    if (char_data == '0' || char_data == '1' || char_data == ' ') {
      input += char_data; // Добавление символа к строке ввода

      if (char_data == ' ') { // Проверка на завершение байта
        if (input.length() % 9 == 0) { // Проверка, что строка содержит целое количество байт
          for (int j = 0; j < input.length(); j += 9) { // Обработка каждого байта в строке
            char binary_data[9]; // Создание массива для хранения двоичных данных (8 бит + завершающий нулевой символ)
            for (int i = 0; i < 8; i++) { // Инициализация массива binary_data
              binary_data[i] = input[j + i];
            }
            binary_data[8] = '\0'; // Установка завершающего нулевого символа

            char char_data = 0; // Инициализация переменной для хранения ASCII символов

            for (int i = 0; i < 8; i++) { // Преобразование двоичных данных в ASCII символы
              char_data |= (binary_data[i] - '0') << (7 - i); // Сдвиг и объединение битов
            }

            Serial.print(char_data); // Вывод ASCII символа в Serial порт
          }
          input = ""; // Очистка строки ввода для следующей порции данных
        }
      }
    }
  }
}















// C++ code в char
void setup() {
  Serial.begin(9600); // Инициализация Serial порта
}

void loop() {
  static String input; // Переменная для хранения ввода
  if (Serial.available()) { // Проверка наличия данных в Serial порту
    char char_data = Serial.read(); // Считывание символа из Serial порта

    if (char_data == '0' || char_data == '1' || char_data == ' ') {
      input += char_data; // Добавление символа к строке ввода

      if (input.length()%11 == 0) { // Проверка, что строка содержит целое количество байт
        if (char_data == '1') { // Проверка на завершение байта
          for (int j = 0; j < input.length(); j += 12) { // Обработка каждого байта в строке
            char binary_data[10]; // Создание массива для хранения двоичных данных (8 бит + завершающий нулевой символ)
            for (int i = 0; i < 9; i++) { // Инициализация массива binary_data
              binary_data[i] = input[j + i+1];
            }
            binary_data[9] = '\0'; // Установка завершающего нулевого символа

            char char_data = 0; // Инициализация переменной для хранения ASCII символов
            if (checkParityBit(binary_data)){ // Проверка на чётность
              for (int i = 0; i < 8; i++) { // Преобразование двоичных данных в ASCII символы
                char_data |= (binary_data[i] - '0') << (7 - i); // Сдвиг и объединение битов
              }

              Serial.print(char_data); // Вывод ASCII символа в Serial порт
            }
            else {
              Serial.println("Ошибка бита четности");
            }
          }
          input = ""; // Очистка строки ввода для следующей порции данных
        }
      }
    }
  }
}


bool checkParityBit(const char* binary_data) {
  int count = 0;
  for (int i = 1; i < 9; i++) {
    if (binary_data[i] == '1') {
      count++;
    }
  }
  return count % 2 == 0;
}















// C++ code в char
bool Is_got_data = false;
void setup() {
  Serial.begin(9600); // Инициализация Serial порта
}

void loop() {
  static String input; // Переменная для хранения ввода
  if (Serial.available()) { // Проверка наличия данных в Serial порту
    char char_data = Serial.read(); // Считывание символа из Serial порта
    if (char_data == '0' && (!Is_got_data)){
      Is_got_data = true;
    }
    if ((char_data == '0' || char_data == '1') && (Is_got_data)) {
      input += char_data; // Добавление символа к строке ввода

      if (input.length()%11 == 0) { // Проверка, что строка содержит целое количество байт
        if (char_data == '1') { // Проверка на завершение байта
          for (int j = 0; j < input.length(); j += 12) { // Обработка каждого байта в строке
            char binary_data[10]; // Создание массива для хранения двоичных данных (8 бит + завершающий нулевой символ)
            for (int i = 0; i < 9; i++) { // Инициализация массива binary_data
              binary_data[i] = input[j + i+1];
            }
            binary_data[9] = '\0'; // Установка завершающего нулевого символа

            char char_data = 0; // Инициализация переменной для хранения ASCII символов
            
            if (checkParityBit(binary_data)){ // Проверка на чётность
              for (int i = 0; i < 8; i++) { // Преобразование двоичных данных в ASCII символы
                char_data |= (binary_data[i] - '0') << (7 - i); // Сдвиг и объединение битов
              }

              Serial.print(char_data); // Вывод ASCII символа в Serial порт
            }
            else {
              Serial.println("Ошибка бита четности");
            }
          }
          input = ""; // Очистка строки ввода для следующей порции данных
          Is_got_data = false;
        }
      }
    }
  }
}


bool checkParityBit(const char* binary_data) {
  int count = 0;
  for (int i = 1; i < 9; i++) {
    if (binary_data[i] == '1') {
      count++;
    }
  }
  return count % 2 == 0;
}







































//из char в binary

//void setup() {
//  Serial.begin(9600); // Инициализация Serial порта
//}
//
//void loop() {
//  if (Serial.available()) { // Проверка наличия данных в Serial порту
//    char char_data = Serial.read(); // Считывание символа из Serial порта
//  char bin_data[8];
//    for (int i = 7; i >= 0; i--) { // Преобразование символа в двоичный сигнал и вывод в Serial порт
//      int bit = (char_data >> i) & 1; // Получение каждого бита
//      Serial.print(bit); // Вывод каждого бита в Serial порт
//      // Добавление каждого бита в переменную bin_data
//      if (bit == 1) {
//        bin_data[i] = '1';
//      } else {
//        bin_data[i] = '0';
//      }
//    }
//    Serial.println(); // Переход на новую строку
//    for (int i = 7; i >= 0; i--){
//      Serial.print(bin_data[i]);
//    }
//    Serial.println(); // Вывод переменной bin_data в Serial порт
//  }
//}









void setup() {
  Serial.begin(9600); // Инициализация Serial порта
}

void loop() {
  static String input; // Переменная для хранения ввода
  if (Serial.available()) { // Проверка наличия данных в Serial порту
    char char_data = Serial.read(); // Считывание символа из Serial порта
    input += char_data; // Добавление символа к строке ввода

    if (char_data == '~') { // Проверка на завершение строки
      for (int j = 0; j < input.length()-1; j++) { // Обработка каждого символа в строке
        char bin_data[9]; // Создание массива для хранения двоичных данных (8 бит + завершающий нулевой символ)
        for (int i = 7; i >= 0; i--) { // Преобразование символа в двоичный сигнал и вывод в Serial порт
          int bit = (input[j] >> i) & 1; // Получение каждого бита
          //Serial.print(bit); // Вывод каждого бита в Serial порт
          //if (i > 0) {
            //Serial.print(" "); // Вывод пробела между каждым битом
          //}
          // Добавление каждого бита в массив bin_data
          if (bit == 1) {
            bin_data[7 - i] = '1';
          } else {
            bin_data[7 - i] = '0';
          }
        }
        bin_data[8] = '\0'; // Установка завершающего нулевого символа
        Serial.print(" "); // Вывод пробела между каждым байтом
        Serial.print(bin_data); // Вывод массива bin_data в Serial порт
      }
      Serial.println(); // Переход на новую строку
      input = ""; // Очистка строки ввода для следующей порции данных
    }
  }
}










































// C++ code в бинарный
void setup() {
  Serial.begin(9600); // Инициализация Serial порта
}

void loop() {
  static String input; // Переменная для хранения ввода
  if (Serial.available()) { // Проверка наличия данных в Serial порту
    char char_data = Serial.read(); // Считывание символа из Serial порта
    input += char_data; // Добавление символа к строке ввода

    if (char_data == '~') { // Проверка на завершение строки
      for (int j = 0; j < input.length()-1; j++) { // Обработка каждого символа в строке
        char bin_data[12]; // Создание массива для хранения двоичных данных (начинающий 0 символ + 8 бит + бит четности+завершающий 1 символ + завершающий нулевой символ)
        
        for (int i = 7; i >= 0; i--) { // Преобразование символа в двоичный сигнал и вывод в Serial порт
          int bit = (input[j] >> i) & 1; // Получение каждого бита
          //Serial.print(bit); // Вывод каждого бита в Serial порт
          //if (i > 0) {
            //Serial.print(" "); // Вывод пробела между каждым битом
          //}
          // Добавление каждого бита в массив bin_data
          if (bit == 1) {
            bin_data[8 - i] = '1';
          } else {
            bin_data[8 - i] = '0';
          }
        }
        bin_data[0] = '0';
        if (checkParityBit(bin_data)){
          bin_data[9] = '0';
        }
        else{
          bin_data[9] = '1';
        }
        
        bin_data[10] = '1';
        
        bin_data[11] = '\0'; // Установка завершающего нулевого символа
        //Serial.print(" "); // Вывод пробела между каждым байтом
        Serial.print(bin_data); // Вывод массива bin_data в Serial порт
      }
      Serial.println(); // Переход на новую строку
      input = ""; // Очистка строки ввода для следующей порции данных
    }
  }
}



bool checkParityBit(const char* binary_data) {
  int count = 0;
  for (int i = 1; i < 9; i++) {
    if (binary_data[i] == '1') {
      count++;
    }
  }
  return count % 2 == 0;
}


































-----------------------------

























// C++ code в бинарный
void setup() {
  Serial.begin(9600); // Инициализация Serial порта
}

void loop() {
  static String input; // Переменная для хранения ввода
  if (Serial.available()) { // Проверка наличия данных в Serial порту
    char char_data = Serial.read(); // Считывание символа из Serial порта
    input += char_data; // Добавление символа к строке ввода

    if (char_data == '~') { // Проверка на завершение строки
      for (int j = 0; j < input.length(); j++) { // Обработка каждого символа в строке
        char bin_data[12]; // Создание массива для хранения двоичных данных (начинающий 0 символ + 8 бит + бит четности+завершающий 1 символ + завершающий нулевой символ)
        
        for (int i = 7; i >= 0; i--) { // Преобразование символа в двоичный сигнал и вывод в Serial порт
          int bit = (input[j] >> i) & 1; // Получение каждого бита
          //Serial.print(bit); // Вывод каждого бита в Serial порт
          //if (i > 0) {
            //Serial.print(" "); // Вывод пробела между каждым битом
          //}
          // Добавление каждого бита в массив bin_data
          if (bit == 1) {
            bin_data[8 - i] = '1';
          } else {
            bin_data[8 - i] = '0';
          }
        }
        bin_data[0] = '0';
        if (checkParityBit(bin_data)){
          bin_data[9] = '0';
        }
        else{
          bin_data[9] = '1';
        }
        
        bin_data[10] = '1';
        
        bin_data[11] = '\0'; // Установка завершающего нулевого символа
        //Serial.print(" "); // Вывод пробела между каждым байтом
        Serial.print(bin_data); // Вывод массива bin_data в Serial порт
      }
      Serial.println(); // Переход на новую строку
      input = ""; // Очистка строки ввода для следующей порции данных
    }
  }
}



bool checkParityBit(const char* binary_data) {
  int count = 0;
  for (int i = 1; i < 9; i++) {
    if (binary_data[i] == '1') {
      count++;
    }
  }
  return count % 2 == 0;
}

























// C++ code в char
bool Is_got_data = false;
void setup() {
  Serial.begin(9600); // Инициализация Serial порта
}

void loop() {
  static String input; // Переменная для хранения ввода
  if (Serial.available()) { // Проверка наличия данных в Serial порту
    char char_data = Serial.read(); // Считывание символа из Serial порта
    if (char_data == '0' && (!Is_got_data)){
      Is_got_data = true;
    }
    
    if ((char_data == '0' || char_data == '1') && (Is_got_data)) {
      input += char_data; // Добавление символа к строке ввода

      if (input.length()%11 == 0) { // Проверка, что строка содержит целое количество байт
        //Serial.println(input);
        if (char_data == '1') { // Проверка на завершение байта
          for (int j = 0; j < input.length(); j += 12) { // Обработка каждого байта в строке
            char binary_data[10]; // Создание массива для хранения двоичных данных (8 бит + завершающий нулевой символ)
            for (int i = 0; i < 9; i++) { // Инициализация массива binary_data
              binary_data[i] = input[j + i+1];
            }
            int counter_of_1 = 0;
            for (int i = 0; i < 9; i++) {
              if (binary_data[i] == '1') {
                counter_of_1++;
              }
            }
            binary_data[9] = '\0'; // Установка завершающего нулевого символа

            char char_data = 0; // Инициализация переменной для хранения ASCII символов
            
            if (checkParityBit(binary_data)){ // Проверка на чётность
              for (int i = 0; i < 8; i++) { // Преобразование двоичных данных в ASCII символы
                char_data |= (binary_data[i] - '0') << (7 - i); // Сдвиг и объединение битов
              }
              if (char_data == '~'){
                Serial.println();
              }
              else{
                Serial.print(char_data); // Вывод ASCII символа в Serial порт
              }
              }
            else {
              Serial.println("Ошибка бита четности");
            }
          }
          input = ""; // Очистка строки ввода для следующей порции данных
          Is_got_data = false;
        }
      }
    }
  }
}


bool checkParityBit(const char* binary_data) {
  int count = 0;
  for (int i = 1; i < 9; i++) {
    if (binary_data[i] == '1') {
      count++;
    }
  }
  return count % 2 == 0;
}
