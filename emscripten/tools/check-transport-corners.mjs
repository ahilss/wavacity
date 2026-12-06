export function checkTransportCorners(pixels, width, height, leftEdges) {
   if (height !== 48 || leftEdges.some(x => x < 1 || x + 48 > width))
      throw Error('Transport screenshot does not contain full buttons');

   const rgb = (x, y) => pixels.subarray(
      4 * (y * width + x), 4 * (y * width + x) + 3);

   for (const left of leftEdges) {
      const background = rgb(left - 1, 24);
      const face = rgb(left + 8, 8);

      for (const x of [left, left + 47]) {
         for (const y of [0, 47]) {
            const pixel = rgb(x, y);

            if (pixel.every((v, c) =>
               v + 80 < Math.min(background[c], face[c])))
               throw Error('Dark transport corner at (' + x + ', ' + y + ')');
         }
      }
   }
}
