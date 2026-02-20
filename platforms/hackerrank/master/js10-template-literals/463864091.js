

function sides(literals, ...expressions) {
    const area = expressions[0];
    const perimeter = expressions[1];

    const S = perimeter / 2;
    const discriminant = Math.sqrt(S * S - 4 * area);

    const side1 = (S - discriminant) / 2;
    const side2 = (S + discriminant) / 2;

    return [Math.min(side1, side2), Math.max(side1, side2)];
}

