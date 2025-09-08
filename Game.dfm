object FormGame: TFormGame
  Left = 0
  Top = 0
  Caption = 'FormGame'
  ClientHeight = 635
  ClientWidth = 448
  Color = clCream
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  OnCreate = FormCreate
  TextHeight = 15
  object PaintBox1: TPaintBox
    Left = 80
    Top = 80
    Width = 345
    Height = 313
    Color = clBurlywood
    ParentColor = False
    OnMouseDown = PaintBox1MouseDown
    OnPaint = PaintBox1Paint
  end
  object LabelScore: TLabel
    Left = 176
    Top = 20
    Width = 95
    Height = 28
    Caption = 'LabelScore'
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -20
    Font.Name = 'Segoe UI'
    Font.Style = []
    ParentFont = False
  end
  object PaintBox2: TPaintBox
    Left = 166
    Top = 448
    Width = 105
    Height = 105
  end
  object ButtonExit: TButton
    Left = 8
    Top = 20
    Width = 25
    Height = 25
    Caption = #8592
    TabOrder = 0
    OnClick = ButtonExitClick
  end
  object ButtonReset: TButton
    Left = 184
    Top = 586
    Width = 75
    Height = 25
    Caption = 'Reset'
    TabOrder = 1
    OnClick = ButtonResetClick
  end
end
