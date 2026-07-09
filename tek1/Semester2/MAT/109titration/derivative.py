##
## EPITECH PROJECT, 2024
## B-MAT-200-STG-2-1-109titration-leo.quinzler
## File description:
## derivative
##

def estimate_second_derivative(derivatives, before_after_derivative):

    print("\nSecond derivative estimated:")

    second_derivatives_estimated = []
    start, end = before_after_derivative
    equivalence_point: list = [0.0, 100000.0]

    start_index = next(i for i, (volume, _) in enumerate(derivatives) if volume == start)
    end_index = next(i for i, (volume, _) in enumerate(derivatives) if volume == end)

    for i in range(start_index, end_index):
        volume_curr, deriv_curr = derivatives[i]
        volume_next, deriv_next = derivatives[i + 1]

        if i == start_index:
            print(f"{volume_curr:.1f} ml -> {deriv_curr:.2f}")
            second_derivatives_estimated.append((volume_curr, deriv_curr))

        for j in range(1, 11):
            volume = volume_curr + 0.1 * j
            if volume >= volume_next:

                if i < end_index - 1 or (i == end_index - 1 and volume < volume_next):
                    interpolation_factor = (volume - volume_curr) / volume_diff
                    interpolated_deriv = deriv_curr + deriv_diff * interpolation_factor
                    print(f"{volume:.1f} ml -> {interpolated_deriv:.2f}")
                    second_derivatives_estimated.append((volume, interpolated_deriv))
                break

            deriv_diff = deriv_next - deriv_curr
            volume_diff = volume_next - volume_curr

            interpolation_factor = (volume - volume_curr) / volume_diff
            interpolated_deriv = deriv_curr + deriv_diff * interpolation_factor

            second_derivatives_estimated.append((volume, interpolated_deriv))
            print(f"{volume:.1f} ml -> {interpolated_deriv:.2f}")

            if abs(interpolated_deriv) < equivalence_point[1]:
                equivalence_point[0] = volume
                equivalence_point[1] = interpolated_deriv

    last_interpolated_volume, _ = second_derivatives_estimated[-1]

    if last_interpolated_volume < derivatives[end_index][0]:
        volume_last, deriv_last = derivatives[end_index]
        print(f"{volume_last:.1f} ml -> {deriv_last:.2f}")
        second_derivatives_estimated.append((volume_last, deriv_last))

    print("\nEquivalence point at {:.1f} ml".format(equivalence_point[0]))

    return second_derivatives_estimated


def calculate_second_derivative(derivatives):

    print("Second derivative:")

    second_derivatives = []

    for i in range(1, len(derivatives) - 1):

        volume_prev, deriv_prev = derivatives[i - 1]
        volume, deriv = derivatives[i]
        volume_next, deriv_next = derivatives[i + 1]

        dv1 = volume - volume_prev
        dv2 = volume_next - volume
        dd1 = deriv - deriv_prev
        dd2 = deriv_next - deriv

        partial_derivative_1 = (dd1 / dv1) * dv2
        partial_derivative_2 = (dd2 / dv2) * dv1

        second_derivative = (partial_derivative_1 + partial_derivative_2) / (dv1 + dv2)
        second_derivatives.append((volume, second_derivative))

        print(f"{volume:.1f} ml -> {second_derivative:.2f}")

    return second_derivatives


def calculate_first_derivative(volumes, ph_values):

    print("Derivative:")

    derivatives = []
    equivalence_point: list = [0.0, 0.0]
    before_after_derivative: list = [0.0, 0.0]

    for i in range(1, len(volumes) - 1):

        dv1 = volumes[i] - volumes[i - 1]
        dv2 = volumes[i + 1] - volumes[i]
        dp1 = ph_values[i] - ph_values[i - 1]
        dp2 = ph_values[i + 1] - ph_values[i]

        partial_derivative_1 = (dp1 / dv1) * dv2
        partial_derivative_2 = (dp2 / dv2) * dv1

        total_derivative = (partial_derivative_1 + partial_derivative_2) / (dv1 + dv2)

        derivatives.append((volumes[i], total_derivative))

        print(f"{volumes[i]:.1f} ml -> {total_derivative:.2f}")

        if total_derivative > equivalence_point[1]:
            equivalence_point[0] = volumes[i]
            equivalence_point[1] = total_derivative
            before_after_derivative[0] = volumes[i - 1]
            before_after_derivative[1] = volumes[i + 1]

    print("\nEquivalence point at " f"{equivalence_point[0]:.1f} ml\n")

    return derivatives, before_after_derivative
