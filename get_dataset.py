import yfinance as yf

# Fetch 5 years of daily BTC-USD data (or use interval="1h" for hourly up to 730 days)
df = yf.Ticker("BTC-USD").history(period="2y", interval="1h")

# Save to CSV for your ML model
df.to_csv("btc_historical.csv")
print(df.head())

import csv
from datetime import datetime

with open("btc_historical.csv", mode="r", newline="", encoding="utf-8") as file:
  reader = csv.DictReader(file)

  # Optional: Print all available field names
  print("Fields:", reader.fieldnames)

  # Access specific fields by column name
  w = open("date_price_2_year_hourly.kv", "w")
  for row in reader:
    dt_str = row["Datetime"]
    dt = datetime.fromisoformat(dt_str)
    dt_timestamp = int(dt.timestamp())
    price = row["Open"]
    w.write(f"{dt_timestamp} {price}\n")
  w.close()
    #w.write(f"{datetime} = {price}")
