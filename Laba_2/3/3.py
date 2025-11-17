import pandas as pd
import matplotlib.pyplot as plt
from io import StringIO


def task1():
    groups_df = pd.read_excel('students_info.xlsx')

    with open('results_ejudge.html', 'r', encoding='utf-8') as f:
        html_content = f.read()

    # Чтение таблицы из HTML
    ejudge_df = pd.read_html(StringIO(html_content))[0]

    # Переименовываем столбец с логинами
    ejudge_df = ejudge_df.rename(columns={'User': 'login'})

    # Объединяем данные
    merged_df = pd.merge(groups_df, ejudge_df, on='login')

    # Подсчет решенных задач (ненулевые баллы в задачах A-H)
    problem_cols = ['A', 'B', 'C', 'D', 'E', 'F', 'G', 'H']
    merged_df['solved_count'] = (merged_df[problem_cols] > 0).sum(axis=1)

    # График по факультетским группам
    plt.figure(figsize=(15, 6))

    plt.subplot(1, 2, 1)
    faculty_avg = merged_df.groupby('group_faculty')['solved_count'].mean().sort_index()
    faculty_avg.plot(kind='bar', color='skyblue')
    plt.title('Среднее количество решенных задач\nпо факультетским группам')
    plt.xlabel('Факультетская группа')
    plt.ylabel('Среднее количество решенных задач')
    plt.grid(True, alpha=0.3)

    # График по группам информатики
    plt.subplot(1, 2, 2)
    informatics_avg = merged_df.groupby('group_out')['solved_count'].mean().sort_index()
    informatics_avg.plot(kind='bar', color='lightcoral')
    plt.title('Среднее количество решенных задач\nпо группам информатики')
    plt.xlabel('Группа по информатике')
    plt.ylabel('Среднее количество решенных задач')
    plt.grid(True, alpha=0.3)

    plt.tight_layout()
    plt.show()

    return merged_df


def task2(merged_df):
    print("\n Подсчёт для 2 задачи")

    # Студенты, которые прошли >1 теста в задачах G или H (>10 баллов)
    strong_students = merged_df[(merged_df['G'] > 10) | (merged_df['H'] > 10)]

    print(f"Всего студентов с >1 теста в G или H: {len(strong_students)}")

    print("\nРАСПРЕДЕЛЕНИЕ ПО ФАКУЛЬТЕТСКИМ ГРУППАМ:")
    faculty_dist = strong_students['group_faculty'].value_counts().sort_index()
    for group, count in faculty_dist.items():
        print(f"Группа {group}: {count} студентов")

    print("\nРАСПРЕДЕЛЕНИЕ ПО ГРУППАМ ИНФОРМАТИКИ:")
    informatics_dist = strong_students['group_out'].value_counts().sort_index()
    for group, count in informatics_dist.items():
        print(f"Группа {group}: {count} студентов")

    return strong_students


# Запуск программы
merged_data = task1()
strong_students = task2(merged_data)

# Дополнительная статистика
print(f"\nИтого")
print(f"Всего студентов в объединенных данных: {len(merged_data)}")
print(f"Студентов с >1 теста в G или H: {len(strong_students)}")
print(f"Доля сильных студентов: {len(strong_students) / len(merged_data) * 100:.1f}%")
