"""The outline of real mountains, seen from a real place: the highest angle in each direction, from the Copernicus DEM (30 m).

Produced using Copernicus WorldDEM-30, (c) DLR e.V. 2010-2014 and (c) Airbus Defence and Space GmbH 2014-2018, provided under COPERNICUS by the European Union and ESA; all rights reserved."""
import os, numpy as np, rasterio
from math import radians, degrees, cos, sin, atan2
DEM = os.environ.get("DEM", "dem")     # a folder with N44E007.tif and the others, from https://copernicus-dem-30m.s3.amazonaws.com/
tiles = {}
def height(lat, lon):
    out = np.zeros(lat.shape)
    la, lo = np.floor(lat).astype(int), np.floor(lon).astype(int)
    for a, o in {(int(x), int(y)) for x, y in zip(la.ravel(), lo.ravel())}:
        if (a, o) not in tiles:
            try: tiles[a, o] = rasterio.open(f"{DEM}/N{a:02d}E{o:03d}.tif").read(1)
            except Exception: tiles[a, o] = None
        z = tiles[a, o]
        if z is None: continue
        m = (la == a) & (lo == o); h, w = z.shape
        r = np.clip((a + 1 - lat[m]) * h, 0, h - 1.001); c = np.clip((lon[m] - o) * w, 0, w - 1.001)
        i, j = r.astype(int), c.astype(int); u, v = r - i, c - j
        out[m] = (z[i, j]*(1-u)*(1-v) + z[i+1, j]*u*(1-v) + z[i, j+1]*(1-u)*v + z[i+1, j+1]*u*v)
    return out
def horizon(eye, peak, wide, far, near=300, up=30, n=720):
    R = 6371000.0; lat0, lon0 = eye
    k = cos(radians(lat0))
    bearing = atan2((peak[1]-lon0)*k, peak[0]-lat0)
    az = bearing + np.radians(np.linspace(-wide/2, wide/2, n))
    d = np.arange(near, far, 25.0)
    z0 = height(np.array([lat0]), np.array([lon0]))[0] + up
    A, D = np.meshgrid(az, d, indexing="ij")
    H = height(lat0 + np.degrees(D*np.cos(A)/R), lon0 + np.degrees(D*np.sin(A)/R/k))
    ang = np.degrees(np.arctan2(H - z0 - 0.87*D*D/(2*R), D))
    return ang.max(1), D[0][ang.argmax(1)], degrees(bearing) % 360, z0
