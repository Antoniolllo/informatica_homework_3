import numpy as np
from PIL import Image
import os


def process_images():
    path = r"C:\Users\L9057\OneDrive\Рабочий стол\informatica_homework_3\Laba_3"

    # Создаем папку для результатов
    result_folder = os.path.join(path, "result")

    # Обрабатываем каждый файл
    for file in os.listdir(path):
        if file.lower().endswith(('.jpg', '.jpeg', '.png', '.bmp')):
            # Читаем картинку
            img = Image.open(os.path.join(path, file))
            data = np.array(img, dtype=float)

            # Находим мин и макс
            min_val = np.min(data)
            max_val = np.max(data)

            # Растягиваем контраст
            if max_val > min_val:
                new_data = (data - min_val) * (255 / (max_val - min_val))
            else:
                new_data = data

            # Сохраняем результат
            result = Image.fromarray(np.clip(new_data, 0, 255).astype(np.uint8))
            result.save(os.path.join(result_folder, f"enhanced_{file}"))

            print(f"Обработано: {file}")


# Запускаем
process_images()
