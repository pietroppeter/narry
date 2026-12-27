"""The fft extension of the standard: the Fourier transforms."""
from . import _one, astype


def _along(name):
    return (lambda x, /, *, n=None, axis=-1, norm="backward": _one(name, x, n=n, axis=axis, norm=norm))


def _over(name):
    return (lambda x, /, *, s=None, axes=None, norm="backward": _one(name, x, s=s, axes=axes, norm=norm))


def _shifted(name):
    return (lambda x, /, *, axes=None: _one(name, x, axes=axes))


def _frequencies(name):
    def frequencies(n, /, *, d=1.0, dtype=None, device=None):
        x = _one(name, n=n, d=d)
        x = x if dtype is None else astype(x, dtype)
        return x if device is None else x.to_device(device)
    return frequencies


fft, ifft, rfft, irfft, hfft, ihfft = map(_along, ("fft", "ifft", "rfft", "irfft", "hfft", "ihfft"))
fftn, ifftn, rfftn, irfftn = map(_over, ("fftn", "ifftn", "rfftn", "irfftn"))
fftshift, ifftshift = map(_shifted, ("fftshift", "ifftshift"))
fftfreq, rfftfreq = map(_frequencies, ("fftfreq", "rfftfreq"))
