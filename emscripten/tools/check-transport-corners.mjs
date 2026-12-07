export function checkTransportCorners(pixels, width, height, leftEdges) {
   if (height < 2 || leftEdges.some(x => x < 1 || x + height > width))
      throw Error('Transport screenshot does not contain full buttons');

   const rgb = (x, y) => pixels.subarray(
      4 * (y * width + x), 4 * (y * width + x) + 3);

   for (const left of leftEdges) {
      const background = rgb(left - 1, Math.floor(height / 2));
      const face = rgb(left + 8, 8);

      for (const x of [left, left + height - 1]) {
         for (const y of [0, height - 1]) {
            const pixel = rgb(x, y);

            if (pixel.every((v, c) =>
               v + 80 < Math.min(background[c], face[c])))
               throw Error('Dark transport corner at (' + x + ', ' + y + ')');
         }
      }
   }
}
