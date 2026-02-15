import QtQuick

Canvas {
    id: canvas
    anchors.fill: parent

    property var annotations: appController.annotations

    onAnnotationsChanged: requestPaint()

    onPaint: {
        var ctx = getContext("2d")
        ctx.clearRect(0, 0, width, height)

        for (var i = 0; i < annotations.length; i++) {
            var ann = annotations[i]
            var t = ann.type || "highlight"
            ctx.globalAlpha = ann.opacity || 1.0

            if (t === "highlight") {
                ctx.strokeStyle = ann.color || "#00D4FF"
                ctx.lineWidth = ann.lineWidth || 3
                ctx.setLineDash([8, 6])
                ctx.strokeRect(ann.x || 20, ann.y || 20, ann.w || 180, ann.h || 100)
                ctx.setLineDash([])
            } else if (t === "arrow") {
                var x1 = ann.fromX || 40
                var y1 = ann.fromY || 40
                var x2 = ann.toX || 180
                var y2 = ann.toY || 180
                ctx.strokeStyle = ann.color || "#00D4FF"
                ctx.fillStyle = ann.color || "#00D4FF"
                ctx.lineWidth = 3

                ctx.beginPath()
                ctx.moveTo(x1, y1)
                ctx.lineTo(x2, y2)
                ctx.stroke()

                var angle = Math.atan2(y2 - y1, x2 - x1)
                var size = 12
                ctx.beginPath()
                ctx.moveTo(x2, y2)
                ctx.lineTo(x2 - size * Math.cos(angle - 0.45), y2 - size * Math.sin(angle - 0.45))
                ctx.lineTo(x2 - size * Math.cos(angle + 0.45), y2 - size * Math.sin(angle + 0.45))
                ctx.closePath()
                ctx.fill()
            } else if (t === "numbered_step") {
                ctx.strokeStyle = ann.color || "#00D4FF"
                ctx.lineWidth = 3
                ctx.strokeRect(ann.x || 20, ann.y || 20, ann.w || 240, ann.h || 120)

                ctx.fillStyle = ann.color || "#00D4FF"
                ctx.beginPath()
                ctx.arc((ann.x || 20) + 14, (ann.y || 20) + 14, 14, 0, Math.PI * 2)
                ctx.fill()

                ctx.fillStyle = "white"
                ctx.font = "bold 14px sans-serif"
                ctx.fillText(String(ann.step || 1), (ann.x || 20) + 9, (ann.y || 20) + 19)
            }
        }
    }
}
