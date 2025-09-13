// 基于准备好的dom，初始化echarts实例
var patChart;
function getPattern(){
  patChart = echarts.init(document.getElementById('patterngraph'));

  // 指定图表的配置项和数据
  var option1 = {
      title: {},
      tooltip: {},
      animationDurationUpdate: 1500,
      animationEasingUpdate: 'quinticInOut',
      series: [
        {
          type: 'graph',
          layout: 'force',
          symbolSize: 40,
          roam: true,
          label: {
            show: true,
            fontSize: 16,
          },
          force: {
            repulsion: 300, // 节点之间的斥力因子值
            edgeLength: 170 // 两个节点之间的距离
          },
          edgeSymbol: ['circle', 'arrow'],
          edgeSymbolSize: [4, 10],
          edgeLabel: {
            fontSize: 20
          },
          data: [],
          links: [],
          lineStyle: {
            opacity: 0.9,
            width: 2,
            curveness: 0
          }
        }
      ]
    };

  // 使用刚指定的配置项和数据显示图表。
  patChart.setOption(option1);
}

function processPattern(vertice_num, pattern, pattern_label){
  var nodes = [];
  var linksdata = [];

  // 添加顶点
  for (let i = 0; i < vertice_num; i++) {
    nodes.push({
      name: i.toString(),
      value: pattern_label[i],
      symbolSize: 50,
      draggable: true,
    });
  }

  // 添加边
  for (let i = 0; i < pattern.length; i++) {
    linksdata.push({
      source: pattern[i][0].toString(),
      target: pattern[i][1].toString(),
    });
  }
  result = [nodes, linksdata];
  return result;
}
