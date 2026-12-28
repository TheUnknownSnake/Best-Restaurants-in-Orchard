import sqlite3
import pandas as pd

URL = "https://docs.google.com/spreadsheets/d/e/2PACX-1vSA_qkgNUNVm51HpKcmOotnJGj5eWMFUawc9QrhUTf2erJDp8gL6XJ0GYyVneq1mAZSEOWhKVEZPOfr/pub?output=csv"

# extract
df = pd.read_csv(URL, thousands=",")
df.columns = df.columns.str.strip().str.lower()
df = df.rename(columns=lambda c: "cuisine" if c.startswith("cuisine") else c)
print(df.columns.tolist())

# transform
df = df.rename(columns={"cuisine_group": "cuisine"})
C = df["rating"].mean()
m = 500
v = df["review_count"]
df["score"] = (v * df["rating"] + m * C) / (v + m)

# load
conn = sqlite3.connect("orchard.db")
df.to_sql("restaurants", conn, if_exists="replace", index=False)

# query
query = """
SELECT name, cuisine, rating, review_count, ROUND(score, 2) AS score
FROM restaurants
ORDER BY restaurants.score DESC
LIMIT 10
"""
print(pd.read_sql(query, conn).to_string(index=False))
conn.close()