import pandas as pd

df = pd.read_csv('transactions1.csv')


success_payments = df[df['STATUS'] == 'OK'] # берем столбец из таблицы и сравниваем


biggest = success_payments.nlargest(3, 'SUM') # метод, находящий наибольший элемент
print("Топ-3 самых крупных платежа:")
for i in range(len(biggest)):
    contractor = biggest.iloc[i]['CONTRACTOR'] # взять i строку
    amount = biggest.iloc[i]['SUM']
    print(f"{contractor}: {amount:.2f}")

# Сумма платежей Umbrella
umbrella = success_payments[success_payments['CONTRACTOR'] == 'Umbrella, Inc'] # маска
total = umbrella['SUM'].sum()
print(f"\nСумма платежей Umbrella: {total:.2f}")
