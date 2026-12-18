from sys import argv

MANTISSA_RANGE = range(1, 32)
EXPONENT_RANGE = range(0, 8)


def number_of_measurements(mantissa, exponent):
    return (mantissa << (2 * exponent + 1)) + 1


def nearest_below_and_above(value):
    """Return the closest achievable (measurements, mantissa, exponent) at or below and at or above value.

    Either entry is None if no achievable value exists on that side. For values with several
    representations, the one with the smallest exponent is used.
    """
    below = None
    above = None
    for exponent in EXPONENT_RANGE:
        for mantissa in MANTISSA_RANGE:
            candidate = number_of_measurements(mantissa, exponent)
            if candidate <= value and (below is None or candidate > below[0]):
                below = (candidate, mantissa, exponent)
            if candidate >= value and (above is None or candidate < above[0]):
                above = (candidate, mantissa, exponent)
    return below, above


if len(argv) == 3:
    mantissa = int(argv[1])
    exponent = int(argv[2])
    if mantissa not in MANTISSA_RANGE or exponent not in EXPONENT_RANGE:
        print("mantissa must be 1..31 and exponent must be 0..7")
        exit(1)
    value = number_of_measurements(mantissa, exponent)
    print(f"mantissa = {mantissa}, exponent = {exponent} gives number of measurements = {value}")
elif len(argv) == 2:
    value = int(argv[1])
    below, above = nearest_below_and_above(value)
    if below is not None and below == above:
        print(f"value = {value} is exactly achieved by mantissa = {below[1]}, exponent = {below[2]}")
    else:
        if below is None:
            print(f"value = {value} is below the smallest achievable number of measurements")
        else:
            print(
                f"Nearest below: mantissa = {below[1]}, exponent = {below[2]} giving number of measurements = {below[0]}"
            )
        if above is None:
            print(f"value = {value} is above the largest achievable number of measurements")
        else:
            print(
                f"Nearest above: mantissa = {above[1]}, exponent = {above[2]} giving number of measurements = {above[0]}"
            )
else:
    print(f"Usage {argv[0]} <wanted_value> | <mantissa> <exponent>")
    exit(1)
