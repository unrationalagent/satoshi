# satoshi

Trying to use kamputers to have food

## what the fuck is this doing

1. `get_dataset.py` downloads BTC-USD hourly prices from Yahoo Finance and writes them to `date_price_2_year_hourly.kv` as `timestamp price` lines.
2. `train.c` loads that file, builds 6 features from each timestamp (sine/cosine and scaled values for hour of day and day of week), and trains a linear regression model with gradient descent.
3. The target is the next hour's log return (in basis points), normalized before training.

## Files

- `get_dataset.py` — fetches data and converts it to the `.kv` format
- `train.c` — linear model and training loop
- `include.h` — my custom C+ features hehe
- `*.kv` — generated datasets

## Usage

```sh
pip install yfinance
python get_dataset.py

cc -O2 -o train train.c -lm
./train
```
