//处理返回的数据
resList = [];
UDFpattern = [];
var itemsPerPage = 4; // 每页显示的项数
var currentPage = 1; // 当前页数
var totalPages; // 总页数
pat_label = {};

function confbtn(){
  $('.error_ms').empty();
  //参数正确性
  var thread_num = $('#thread_num').val();
  var block_size = $('#block_size').val();
  if(thread_num == ''){
    $('#thread_error').text('thread num can not be empty');
    return;
  }else if(thread_num < 1 || thread_num > 28){
    $('#thread_error').text('thread num must be in 1-28');
    return;
  }
  if(block_size == ''){
    $('#block_error').text('block size can not be empty');
    return;
  }
  //传输数据
  $.ajax({
    url: '/query/getResult/',
    type: 'POST',
    data: $('#myForm').serialize(),
    success: function(response){
      var obj = JSON.parse(response);
      // console.log(obj);
      var res = processPattern(obj.vertice_num, obj.pattern, obj.pattern_label)
      var nodedatas = res[0];
      var linkdatas = res[1];
      // console.log(nodedatas);
      // console.log(linkdatas);
      patChart.setOption({
        series: [{
            data: nodedatas,
            links: linkdatas
        }]
      });
      $('#costTime').text(obj.data.costTime.toFixed(2).toString() + 's');
      $('#finalCount').text(obj.data.finalCount);
      resList = obj.data.res;
      UDFpattern = obj.pattern;
      pat_label = obj.pattern_label;
      totalPages = Math.ceil(resList.length / itemsPerPage);
      displayResultsOnPage(currentPage);
    },
    error: function(error){
      console.log(error);
    }
  });
}

//----------------------------分页处理--------------------------------------

function displayResultsOnPage(page) {
  // 计算当前页的起始和结束索引
  var startIndex = (page - 1) * itemsPerPage;
  var endIndex = startIndex + itemsPerPage;

  // console.log(page);
  // console.log(startIndex, endIndex);
  
  // 切片数组以获取当前页的项
  var itemsForPage = resList.slice(startIndex, endIndex);
  // 在页面上显示这些项
  for (let i = 0; i < itemsForPage.length; i++) {
    var result = processData(itemsForPage[i], UDFpattern);
    var nodes = result[0];
    var linksdata = result[1];
    setsubgraph('subgraph' + i.toString(), nodes, linksdata);
  }
}

function changePage(delta) {
  currentPage += delta;
  // 确保当前页数在有效范围内
  if (currentPage < 1) {
    currentPage = 1;
  } else if (currentPage > totalPages) {
    currentPage = totalPages;
  }
  // 更新新页数的显示
  displayResultsOnPage(currentPage);
}

//------------------------------开始画图------------------------------------
function setsubgraph(subgraph, nodes, linksdata){
  var myChart = echarts.init(document.getElementById(subgraph), 'shine');
  // 指定图表的配置项和数据
  var option = {
    title: {
      text: subgraph,
      top: 'bottom',
      left: 'left',
    },
    tooltip: {},
    legend: {},
    series: [
      {
        type: 'graph',
        layout: 'force',
        roam: true,
        label: {
          show: true,
          fontSize:16,    
        },
        force: {
          repulsion: 200, // 节点之间的斥力因子值
          edgeLength: 100 // 两个节点之间的距离
        },
        edgeSymbol: ['circle', 'arrow'],
        edgeSymbolSize: [4, 10],
        data: nodes,
        links: linksdata,
        // catagory: categories,
        lineStyle: {
          opacity: 0.9,
          width: 2,
          curveness: 0
        },
      }
    ]
  };
  // 使用刚指定的配置项和数据显示图表。
  myChart.setOption(option);
}

function processData(res, pattern) {
    var nodes = [];
    var linksdata = [];
    var ans = [];

    for (var j = 0; j < pattern.length; j++) {
      var tmp = [];
      for (var k = 0; k < pattern[j].length; k++) {
        tmp.push(res[pattern[j][k]]);
      }
      ans.push(tmp);
    }
    
    getNodes(nodes, res);
    getLinks(linksdata, ans);
    result = [nodes, linksdata];
    return result;
}

function getNodes(nodes, res){
  for(var i = 0; i < res.length; i++){ 
    nodes.push({
      name: res[i].toString(),
      value: pat_label[i],
      symbolSize: 40,
      draggable: true,
      itemStyle: {
        normal: {
          color: '#ECB900'
        }
      }
    });
  }
}

function getLinks(linksdata, ans){
  for (var i = 0; i < ans.length; i++) {
    linksdata.push({
      source: ans[i][0].toString(),
      target: ans[i][1].toString(),
    });
  }
}

window.onload = function () {
  getPattern();
}