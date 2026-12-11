#pragma once

#include <emscripten.h>
#include <wx/dcclient.h>
#include <wx/graphics.h>
#include <wx/toplevel.h>
#include <optional>
#include <vector>

namespace DynamicRangeProcessorPanel
{
class GraphicsPath
{
public:
   void MoveToPoint(double x, double y) { points.emplace_back(x, y); }
   void MoveToPoint(const wxPoint2DDouble& p) { MoveToPoint(p.m_x, p.m_y); }
   void AddLineToPoint(double x, double y) { points.emplace_back(x, y); }
   void AddLineToPoint(const wxPoint2DDouble& p) { MoveToPoint(p); }
   void CloseSubpath() {}
   std::vector<wxPoint> points;
};

struct GraphicsBrush
{
   wxBrush brush;
   std::optional<wxGraphicsPenInfo> gradient;
};

struct GradientPen
{
   wxGraphicsPenInfo info;
};

class GraphicsContext
{
public:
   explicit GraphicsContext(wxPaintDC& dc) : mDC(dc) {}

   GraphicsPath CreatePath() const { return {}; }

   GraphicsBrush CreateBrush(const wxBrush& brush) const
   {
      return { brush, {} };
   }

   GraphicsBrush CreateLinearGradientBrush(
      double x1,
      double y1,
      double x2,
      double y2,
      const wxColour& start,
      const wxColour& end) const
   {
      wxGraphicsPenInfo info;
      info.LinearGradient(x1, y1, x2, y2, start, end);
      return { wxBrush(start), info };
   }

   GraphicsBrush CreateRadialGradientBrush(
      double x1,
      double y1,
      double x2,
      double y2,
      double radius,
      const wxColour& start,
      const wxColour& end) const
   {
      wxGraphicsPenInfo info;
      info.RadialGradient(x1, y1, x2, y2, radius, start, end);
      return { wxBrush(start), info };
   }

   void SetBrush(const GraphicsBrush& brush) { mBrush = brush; }
   void SetBrush(const wxBrush& brush) { mBrush = CreateBrush(brush); }
   GradientPen CreatePen(const wxGraphicsPenInfo& info) const
   {
      return { info };
   }

   void SetPen(const wxPen& pen)
   {
      mPen = pen;
      mPenGradient.reset();
   }

   void SetPen(const GradientPen& pen)
   {
      mPen = wxPen(*wxBLACK, wxRound(pen.info.GetWidth()));
      mPenGradient = pen.info;
   }

   void FillPath(const GraphicsPath& path)
   {
      ApplyBrush();
      mDC.SetPen(*wxTRANSPARENT_PEN);
      mDC.DrawPolygon(path.points.size(), path.points.data());
   }

   void DrawRectangle(double x, double y, double w, double h)
   {
      ApplyBrush();
      ApplyPen();
      mDC.DrawRectangle(x, y, w, h);
   }

   void StrokeLine(double x1, double y1, double x2, double y2)
   {
      ApplyPen();
      mDC.DrawLine(x1, y1, x2, y2);
   }

   void DrawLines(size_t count, const wxPoint2DDouble* points)
   {
      std::vector<wxPoint> pixels;
      pixels.reserve(count);

      for (size_t i = 0; i < count; ++i)
         pixels.emplace_back(wxRound(points[i].m_x), wxRound(points[i].m_y));

      ApplyPen();
      mDC.DrawLines(count, pixels.data());
   }

private:
   void ApplyPen()
   {
      mDC.SetPen(mPen.IsOk() ? mPen : *wxTRANSPARENT_PEN);

      if (mPenGradient)
         ApplyGradient(*mPenGradient, true);
   }

   void ApplyBrush()
   {
      mDC.SetBrush(mBrush.brush.IsOk() ? mBrush.brush : *wxTRANSPARENT_BRUSH);

      if (mBrush.gradient)
         ApplyGradient(*mBrush.gradient, false);
   }

   void ApplyGradient(const wxGraphicsPenInfo& info, bool stroke)
   {
      const auto& stops = info.GetStops();
      std::vector<float> positions;
      std::vector<uint32_t> colors;
      positions.reserve(stops.GetCount());
      colors.reserve(stops.GetCount());

      for (unsigned i = 0; i < stops.GetCount(); ++i) {
         const auto stop = stops.Item(i);
         positions.push_back(stop.GetPosition());
         colors.push_back(stop.GetColour().GetRGBA());
      }

      const bool radial = info.GetGradientType() == wxGRADIENT_RADIAL;
      EM_ASM({
         const ctx = windowMap.get($0).context;
         const g = $5 < 0 ? ctx.createLinearGradient($1,$2,$3,$4) :
            ctx.createRadialGradient($1,$2,0,$3,$4,$5);

         for (let i = 0; i < $8; ++i) {
            const pos = HEAPF32[($6 >> 2) + i];
            if (Number.isFinite(pos) && pos >= 0 && pos <= 1)
               g.addColorStop(pos, makeColorString(HEAPU32[($7 >> 2) + i]));
         }

         if ($9)
            ctx.strokeStyle = g;
         else
            ctx.fillStyle = g;
      }, mDC.GetWindow()->GetTopLevelWindow()->GetCSSId(),
         info.GetStartX(), info.GetStartY(), info.GetEndX(), info.GetEndY(),
         radial ? info.GetRadius() : -1., positions.data(), colors.data(),
         colors.size(), stroke);
   }

   std::optional<wxGraphicsPenInfo> mPenGradient;
   wxPaintDC& mDC;
   wxPen mPen { *wxTRANSPARENT_PEN };
   GraphicsBrush mBrush { *wxTRANSPARENT_BRUSH, {} };
};
}
